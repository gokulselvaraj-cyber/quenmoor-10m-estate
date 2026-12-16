# Levant2Transit Cession

Every change to a levant2transit cession is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2transit cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| status code | code | 3 |
| priority | int | 3 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| country code | code | 2 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |

Owner: Reinsurance team.
