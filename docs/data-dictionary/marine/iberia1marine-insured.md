# Iberia1Marine Insured

Underwriting authority limits apply to the iberia1marine insured; amounts above the limit go to a referral queue.
The iberia1marine insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 12 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| status code | code | 3 |
| country code | code | 2 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
