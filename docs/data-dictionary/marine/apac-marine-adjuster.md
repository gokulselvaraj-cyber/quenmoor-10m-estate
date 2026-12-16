# Apac Marine Adjuster

Every change to a apac marine adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the apac marine adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 16 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| priority | int | 3 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |

Owner: Finance team.
