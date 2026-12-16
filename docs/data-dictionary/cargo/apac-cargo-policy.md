# Apac Cargo Policy

Finance reconciles the apac cargo policy totals against the ledger at the end of each period.
Every change to a apac cargo policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 12 |
| currency code | code | 3 |
| expiry date | date | 8 |
| contact email | str | 80 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |

Owner: Underwriting team.
