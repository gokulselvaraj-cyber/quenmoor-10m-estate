# Amer1Fleet Cancellation

Underwriting authority limits apply to the amer1fleet cancellation; amounts above the limit go to a referral queue.
The amer1fleet cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 16 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| broker ref | str | 14 |

Owner: Claims team.
