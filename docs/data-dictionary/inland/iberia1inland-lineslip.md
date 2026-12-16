# Iberia1Inland Lineslip

Underwriting authority limits apply to the iberia1inland lineslip; amounts above the limit go to a referral queue.
The iberia1inland lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 12 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Reinsurance team.
