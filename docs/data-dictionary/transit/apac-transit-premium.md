# Apac Transit Premium

Every change to a apac transit premium is written to the audit table with the user id and a timestamp.
Finance reconciles the apac transit premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 10 |
| container count | int | 5 |
| peril code | code | 4 |
| broker ref | str | 14 |
| created by | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| quantity | int | 9 |

Owner: Reinsurance team.
