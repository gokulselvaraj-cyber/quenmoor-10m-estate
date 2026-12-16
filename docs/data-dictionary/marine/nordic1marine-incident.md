# Nordic1Marine Incident

The nordic1marine incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1marine incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
