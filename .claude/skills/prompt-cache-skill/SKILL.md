---
name: prompt-caching-skill
description: This skill caches prompts to save tokens, use this at the beginning of each phase to cache architecture and project plan md files
---

# Prompt Caching skill

## Instructions
1 - Use Quick search to find relevant .md files
2 - Cache the .md files using curl api call
3 - Re cache these documents when the ttl for the cached prompt runs past 1h 

## Relevant documentation

**Phase 1 architecture**: Phase 1 of architecture → See [../../ARCHITECTURE_PHASE1.md](../../ARCHITECTURE_PHASE1.md)
**Phase 2 architecture**: Phase 2 of architecture → See [../../ARCHITECTURE_PHASE2.md](../../ARCHITECTURE_PHASE1.md)
**Project Plan** : Order of completion for entire project → See [../../PROJECT_PLAN.md](../../PROJECT_PLAN.md)

## Quick search

Find the files to store in prompt cache using grep:

```bash
grep -i "architecture phase 1" ../../ARCHITECTURE_PHASE1.md
grep -i "pipeline"  ../../ARCHITECTURE_PHASE2.md
grep -i "project plan" ../../PROJECT_PLAN.md
```

## Run prompt cache script

```bash
 bash ./cache_docs.sh
```

Do not change or add flags to these commands
