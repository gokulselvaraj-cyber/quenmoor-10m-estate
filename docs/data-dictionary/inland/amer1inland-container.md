# Amer1Inland Container

The amer1inland container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1inland container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 10 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| country code | code | 2 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Underwriting team.
