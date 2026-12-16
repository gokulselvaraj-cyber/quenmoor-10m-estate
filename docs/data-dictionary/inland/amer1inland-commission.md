# Amer1Inland Commission

Underwriting authority limits apply to the amer1inland commission; amounts above the limit go to a referral queue.
The amer1inland commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| priority | int | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| container count | int | 5 |

Owner: Underwriting team.
