# Amer1Offshore Limit

The amer1offshore limit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1offshore limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Finance team.
