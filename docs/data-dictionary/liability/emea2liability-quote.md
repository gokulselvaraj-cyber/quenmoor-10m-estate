# Emea2Liability Quote

The emea2liability quote is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2liability quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| insured name | str | 60 |

Owner: Finance team.
