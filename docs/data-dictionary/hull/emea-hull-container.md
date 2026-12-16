# Emea Hull Container

Every change to a emea hull container is written to the audit table with the user id and a timestamp.
Finance reconciles the emea hull container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 10 |
| effective date | date | 8 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Finance team.
