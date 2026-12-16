# Iberia Broker Commission

The iberia broker commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia broker commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 16 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| country code | code | 2 |
| status code | code | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |

Owner: Reinsurance team.
