# Apac1Cargo Manifest

Every change to a apac1cargo manifest is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1cargo manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 16 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| settlement date | date | 8 |

Owner: Claims team.
