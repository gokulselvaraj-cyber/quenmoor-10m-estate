# Amer Cargo Manifest

Every change to a amer cargo manifest is written to the audit table with the user id and a timestamp.
Finance reconciles the amer cargo manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 16 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |
| effective date | date | 8 |
| remarks | str | 120 |
| port of loading | str | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
