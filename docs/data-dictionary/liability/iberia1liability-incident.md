# Iberia1Liability Incident

The iberia1liability incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1liability incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 10 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| line count | int | 5 |
| created ts | ts | 26 |
| effective date | date | 8 |
| net amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Finance team.
