# Levant2Transit Renewal

Finance reconciles the levant2transit renewal totals against the ledger at the end of each period.
Every change to a levant2transit renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| cargo class | code | 4 |
| effective date | date | 8 |
| currency code | code | 3 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Operations team.
