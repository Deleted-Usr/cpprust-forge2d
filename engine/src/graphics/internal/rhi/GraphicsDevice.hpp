#pragma once

#include <span>

namespace forge::internal::rhi
{
    class GraphicsDevice
    {
        public:
            virtual ~GraphicsDevice() = default;

        [[nodiscard]]
        virtual Buffer createBuffer(const BufferDesc& desc, std::span<const std::byte> data = {}) = 0;
    };
}
