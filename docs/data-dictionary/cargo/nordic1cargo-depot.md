# Nordic1Cargo Depot

The nordic1cargo depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1cargo depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 10 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |
| country code | code | 2 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
