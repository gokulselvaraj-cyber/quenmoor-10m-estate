# Nordic Offshore Exclusion

Underwriting authority limits apply to the nordic offshore exclusion; amounts above the limit go to a referral queue.
The nordic offshore exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Operations team.
