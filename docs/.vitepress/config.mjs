import { defineConfig } from 'vitepress'

// VitePress site configuration for the my_paint developer documentation.
export default defineConfig({
  title: 'my_paint',
  description: 'A minimalist Paint-like picture editor written in C with CSFML.',
  lang: 'en-US',
  lastUpdated: true,
  cleanUrls: true,

  themeConfig: {
    nav: [
      { text: 'Guide', link: '/guide/introduction' },
      { text: 'Reference', link: '/guide/modules' },
      { text: 'FAQ', link: '/guide/faq' }
    ],

    socialLinks: [
      { icon: 'github', link: 'https://github.com/Jordanamouzoun/MY_PAINT' }
    ],

    editLink: {
      pattern: 'https://github.com/Jordanamouzoun/MY_PAINT/edit/main/docs/:path',
      text: 'Edit this page on GitHub'
    },

    sidebar: [
      {
        text: 'Getting started',
        collapsed: false,
        items: [
          { text: 'Introduction', link: '/guide/introduction' },
          { text: 'Build & run', link: '/guide/getting-started' },
          { text: 'Build system', link: '/guide/build-system' }
        ]
      },
      {
        text: 'How it works',
        collapsed: false,
        items: [
          { text: 'Architecture', link: '/guide/architecture' },
          { text: 'The main loop', link: '/guide/main-loop' },
          { text: 'Event handling', link: '/guide/events' },
          { text: 'Rendering', link: '/guide/rendering' },
          { text: 'Resource management', link: '/guide/resources' }
        ]
      },
      {
        text: 'Reference',
        collapsed: false,
        items: [
          { text: 'Modules', link: '/guide/modules' },
          { text: 'Data structures', link: '/guide/structures' },
          { text: 'Key functions', link: '/guide/functions' }
        ]
      },
      {
        text: 'Project',
        collapsed: false,
        items: [
          { text: 'FAQ', link: '/guide/faq' },
          { text: 'Contributing', link: '/guide/contributing' }
        ]
      }
    ],

    outline: { level: [2, 3], label: 'On this page' },

    docFooter: {
      prev: false,
      next: false
    },

    search: {
      provider: 'local'
    }
  }
})
