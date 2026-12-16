# Levant Offshore Adjuster

The nightly batch picks up open levant offshore adjuster records and carries them into the bordereau extract.
Finance reconciles the levant offshore adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| quantity | int | 9 |
| country code | code | 2 |
| net amount | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| peril code | code | 4 |

Owner: Finance team.
