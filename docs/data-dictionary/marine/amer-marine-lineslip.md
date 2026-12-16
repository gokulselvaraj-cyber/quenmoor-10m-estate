# Amer Marine Lineslip

The amer marine lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer marine lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| contact email | str | 80 |
| remarks | str | 120 |
| country code | code | 2 |
| voyage ref | str | 16 |
| status code | code | 3 |
| port of discharge | str | 5 |

Owner: Operations team.
