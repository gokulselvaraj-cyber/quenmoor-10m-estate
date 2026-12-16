# Iberia1Liability Surveyor

The iberia1liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1liability surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 16 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| line count | int | 5 |
| peril code | code | 4 |
| effective date | date | 8 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
