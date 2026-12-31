use std::error::Error;

pub struct DecodedPrimitive {
    pub positions:  Vec<f32>,
    pub normals:    Vec<f32>,
    pub tex_coords: Vec<f32>,
    pub indices:    Vec<u32>,
}

pub fn decode_model(bytes: &[u8]) -> Result<Vec<DecodedPrimitive>, Box<dyn Error>> {
    let (document, buffers, _images) = gltf::import_slice(bytes)?;

    let mut primitives = Vec::new();

    for mesh in document.meshes() {
        for primitive in mesh.primitives() {
            if primitive.mode() != gltf::mesh::Mode::Triangles {
                return Err("Unsupported primitive topology".into());
            }

            let reader = primitive.reader(|buffer| Some(&buffers[buffer.index()]));

            let positions: Vec<f32> = reader
                .read_positions()
                .ok_or("Missing vertex positions")?
                .flatten()
                .collect();

            let normals = reader
                .read_normals()
                .map(|values| values.flatten().collect())
                .unwrap_or_default();

            let tex_coords = reader
                .read_tex_coords(0)
                .map(|values| values.into_f32().flatten().collect())
                .unwrap_or_default();

            let vertex_count = u32::try_from(positions.len() / 3)?;

            let indices = reader
                .read_indices()
                .map(|values| values.into_u32().collect())
                .unwrap_or_else(|| (0..vertex_count).collect());

            primitives.push(DecodedPrimitive {
                positions,
                normals,
                tex_coords,
                indices,
            });
        }
    }

    Ok(primitives)
}
