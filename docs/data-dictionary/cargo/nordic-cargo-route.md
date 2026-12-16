# Nordic Cargo Route

Underwriting authority limits apply to the nordic cargo route; amounts above the limit go to a referral queue.
The nordic cargo route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 10 |
| line count | int | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
