# Emea1Offshore Peril

Underwriting authority limits apply to the emea1offshore peril; amounts above the limit go to a referral queue.
The emea1offshore peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| status code | code | 3 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Finance team.
