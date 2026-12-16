# Nordic1Hull Route

The nordic1hull route is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1hull route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 10 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| line count | int | 5 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| effective date | date | 8 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Underwriting team.
