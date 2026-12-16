# Iberia Project Commission

The nightly batch picks up open iberia project commission records and carries them into the bordereau extract.
Finance reconciles the iberia project commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |
| effective date | date | 8 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| country code | code | 2 |

Owner: Operations team.
