# Emea1Liability Exclusion

The emea1liability exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1liability exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 16 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| line count | int | 5 |

Owner: Finance team.
