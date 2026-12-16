# Amer1Fleet Lineslip

The amer1fleet lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1fleet lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| created by | str | 12 |

Owner: Reinsurance team.
