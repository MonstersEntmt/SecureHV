// AUTO-GENERATED with x86cpuid
// Do not modify

#include "cpuids.h"

#include <stdio.h>

{% macro structFields reg, fields %}
        printf("    {{ reg }}\n");
    {% for field in fields %}
        {% if field.type != "reserved" %}
            {% if len(field.values) > 0 %}
        {
            uint32_t fieldValue = ({{ reg }} >> {{ field.start }}) & 0x{{ f"{(1 << field.bits) - 1:X}" }};
            switch (fieldValue)
            {
                {% for value in field.values %}
            case {{ value.id }}: printf("      {{ field.name }}: {{ value.name }} ({{ value.id }})\n"); break;
                {% endfor %}
            default: printf("      {{ field.name }}: Unknown (%u)\n", fieldValue); break;
            }
        }
            {% elif field.bits == 1 %}
        printf("      {{ field.name }}: %s\n", (({{ reg }} >> {{ field.start }}) & 1) ? "True" : "False");
            {% elif field.type == "string" %}
        {
            char buf[5] { '\0', '\0', '\0', '\0', '\0' };
            uint32_t fieldValue = ({{ reg }} >> {{ field.start }}) & 0x{{ f"{(1 << field.bits) - 1:X}" }};
            memcpy(buf, &fieldValue, 4);
            printf("      {{ field.name }}: %s\n", buf);
        }
            {% else %}
        printf("      {{ field.name }}: %u\n", ({{ reg }} >> {{ field.start }}) & 0x{{ f"{(1 << field.bits) - 1:X}" }});
            {% endif %}
        {% endif %}
    {% endfor %}
{% endmacro %}

void cpuids_printout()
{
    uint32_t eax, ebx, ecx, edx;
{% for leaf in leafs %}
    printf("CPUID 0x{{ f"{leaf.id:08X}" }} {{ leaf.name }}\n");
    {% for subleaf in leaf.subleafs %}
        {% if subleaf.lastID != subleaf.id %}
    for (uint32_t i = {{ subleaf.id }}; i <= {{ subleaf.lastID }}; ++i)
    {
        __cpuid_count(0x{{ f"{leaf.id:08X}" }}, i, eax, ebx, ecx, edx);
        
        printf("  0x%02X\n", i);
            {{ structFields("eax", subleaf.eax.fields) }}
            {{ structFields("ebx", subleaf.ebx.fields) }}
            {{ structFields("ecx", subleaf.ecx.fields) }}
            {{ structFields("edx", subleaf.edx.fields) }}
    }
        {% else %}
    __cpuid_count(0x{{ f"{leaf.id:08X}" }}, 0x{{ f"{subleaf.id:02X}" }}, eax, ebx, ecx, edx);
    printf("  0x{{ f"{subleaf.id:02X}" }}\n");
            {{ structFields("eax", subleaf.eax.fields) }}
            {{ structFields("ebx", subleaf.ebx.fields) }}
            {{ structFields("ecx", subleaf.ecx.fields) }}
            {{ structFields("edx", subleaf.edx.fields) }}
        {% endif %}
    {% endfor %}
{% endfor %}
}