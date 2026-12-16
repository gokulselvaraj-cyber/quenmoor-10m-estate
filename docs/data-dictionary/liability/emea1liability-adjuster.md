# Emea1Liability Adjuster

The emea1liability adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1liability adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 10 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| vessel name | str | 40 |
| contact email | str | 80 |
| remarks | str | 120 |
| quantity | int | 9 |
| port of loading | str | 5 |
| broker ref | str | 14 |

Owner: Finance team.
