# Iberia Reinsurance Recovery

The iberia reinsurance recovery is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia reinsurance recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| container count | int | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| created by | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Finance team.
