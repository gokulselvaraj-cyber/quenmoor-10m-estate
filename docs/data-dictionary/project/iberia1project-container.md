# Iberia1Project Container

Every change to a iberia1project container is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1project container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 16 |
| remarks | str | 120 |
| expiry date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
