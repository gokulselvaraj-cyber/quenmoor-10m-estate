# Gulf Fleet Reserve

The gulf fleet reserve is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf fleet reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Claims team.
