# Fleet Treaty

The fleet treaty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the fleet treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| updated ts | ts | 26 |
| status code | code | 3 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| remarks | str | 120 |

Owner: Operations team.
