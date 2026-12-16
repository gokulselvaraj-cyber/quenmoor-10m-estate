# Levant Liability Lineslip

Finance reconciles the levant liability lineslip totals against the ledger at the end of each period.
Every change to a levant liability lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| country code | code | 2 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Finance team.
