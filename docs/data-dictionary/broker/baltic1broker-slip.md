# Baltic1Broker Slip

Underwriting authority limits apply to the baltic1broker slip; amounts above the limit go to a referral queue.
The baltic1broker slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| container count | int | 5 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Finance team.
