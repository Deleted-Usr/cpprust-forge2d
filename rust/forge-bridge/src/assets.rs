#[cxx::bridge(namespace = "forge::rust")]
mod ffi {
    struct DecodedImage {
        width:  u32,
        height: u32,
        pixels: Vec<u8>,
    }

    pub struct DecodedPrimitive {
        pub positions:  Vec<f32>,
        pub normals:    Vec<f32>,
        pub tex_coords: Vec<f32>,
        pub indices:    Vec<u32>,
    }

    extern "Rust" {
        fn decode_image(bytes: &[u8]) -> Result<DecodedImage>;
        fn decode_model(bytes: &[u8]) -> Result<Vec<DecodedPrimitive>>;
    }
}

fn decode_image(bytes: &[u8]) -> Result<ffi::DecodedImage, forge_assets::ImageError> {
    let image = forge_assets::decode_image(bytes)?;

    Ok(ffi::DecodedImage {
        width:  image.width,
        height: image.height,
        pixels: image.pixels,
    })
}

fn decode_model(bytes: &[u8]) -> Result<Vec<ffi::DecodedPrimitive>, Box<dyn std::error::Error>> {
    let primitives = forge_assets::decode_model(bytes)?;

    Ok(primitives.into_iter().map(|primitive| {
        ffi::DecodedPrimitive {
            positions:  primitive.positions,
            normals:    primitive.normals,
            tex_coords: primitive.tex_coords,
            indices:    primitive.indices,
        }
    }).collect())
}
