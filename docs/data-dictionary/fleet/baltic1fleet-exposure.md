# Baltic1Fleet Exposure

Underwriting authority limits apply to the baltic1fleet exposure; amounts above the limit go to a referral queue.
The baltic1fleet exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 12 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| container count | int | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |
| quantity | int | 9 |
| contact email | str | 80 |

Owner: Underwriting team.
