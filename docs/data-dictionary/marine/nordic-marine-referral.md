# Nordic Marine Referral

The nordic marine referral is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic marine referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 12 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| status code | code | 3 |

Owner: Underwriting team.
