# Amer Offshore Cancellation

Underwriting authority limits apply to the amer offshore cancellation; amounts above the limit go to a referral queue.
The amer offshore cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| created by | str | 12 |
| port of loading | str | 5 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Underwriting team.
