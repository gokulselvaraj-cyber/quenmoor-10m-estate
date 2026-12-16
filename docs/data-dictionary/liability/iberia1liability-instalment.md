# Iberia1Liability Instalment

The iberia1liability instalment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1liability instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 10 |
| remarks | str | 120 |
| country code | code | 2 |
| approved flag | bool | 1 |
| status code | code | 3 |
| line count | int | 5 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| created by | str | 12 |

Owner: Reinsurance team.
