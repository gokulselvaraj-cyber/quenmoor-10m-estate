# Nordic1Fleet Salvage

The nordic1fleet salvage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1fleet salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 16 |
| settlement date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
