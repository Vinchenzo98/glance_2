---
name: prompt-caching-skill
description: This skill caches prompts to save tokens, use this at the beginning of each phase to cache architecture and project plan md files
---

# Your Skill Name
Prompt caching skill

## Instructions
1 - Use Quick search to find relevant .md files
2 - Cache the .md files using curl api call

## Relevant documentation

**Phase 1 architecture**: Phase 1 of architecture → See [../../ARCHITECTURE_PHASE1.md](../../ARCHITECTURE_PHASE1.md)
**Phase 2 architecture**: Phase 2 of architecture → See [../../ARCHITECTURE_PHASE2.md](../../ARCHITECTURE_PHASE1.md)
**Project Plan** : Order of completion for entire project → See [../../PROJECT_PLAN.md](../../PROJECT_PLAN.md)

## Quick search

Find the files to store in prompt cache using grep:

```bash
grep -i "revenue" reference/finance.md
grep -i "pipeline" reference/sales.md
grep -i "api usage" reference/product.md
```


## Prompt cache

Run the curl command to cache prompt to save tokens

```bash

    curl https://api.anthropic.com/v1/messages \
  -H "content-type: application/json" \
  -H "x-api-key: $ANTHROPIC_API_KEY" \
  -H "anthropic-version: 2023-06-01" \
  -d '{
    "model": "claude-sonnet-4-20250514",
    "max_tokens": 1024,
    "system": [
      {
        "type": "text",
        "text": "'"$CACHED_MD_FILES"'",
        "cache_control": {"type": "ephemeral"}
      }
    ],
    "messages": [
      {
        "role": "user",
        "content": "Analyze the major themes in Pride and Prejudice."
      }
    ]
  }'
```

Do not change or add flags to these commands
