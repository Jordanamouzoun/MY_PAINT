---
layout: home

hero:
  name: my_paint
  text: A Paint-like editor in C
  tagline: A small raster image editor built from scratch with CSFML — pencil, eraser, shapes, colours, import and save.
  actions:
    - theme: brand
      text: Introduction
      link: /guide/introduction
    - theme: alt
      text: Build & run
      link: /guide/getting-started
    - theme: alt
      text: Architecture
      link: /guide/architecture

features:
  - icon: 🎨
    title: A real GUI, from scratch
    details: Toolbar, buttons, tool sub-menus, a colour palette and a drawing canvas — all drawn with the C binding of SFML.
  - icon: 🧠
    title: Memory-safe by design
    details: Every GPU resource is created once and freed in a single teardown path. Verified with AddressSanitizer, LeakSanitizer and UBSan.
  - icon: 🧩
    title: One concern per file
    details: The code is split into small, focused translation units behind a single public header, paint.h.
  - icon: 📦
    title: Runs in two commands
    details: A Dockerfile bundles the compiler, CSFML and a virtual display, so a fresh checkout runs anywhere.
---
