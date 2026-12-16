# Amer1Cargo Renewal

Every change to a amer1cargo renewal is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1cargo renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| expiry date | date | 8 |
| status code | code | 3 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| vessel name | str | 40 |

Owner: Claims team.
