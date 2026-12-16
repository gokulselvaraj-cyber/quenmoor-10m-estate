# Iberia1Hull Exposure

Underwriting authority limits apply to the iberia1hull exposure; amounts above the limit go to a referral queue.
The iberia1hull exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |
| quantity | int | 9 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| status code | code | 3 |
| created ts | ts | 26 |

Owner: Underwriting team.
