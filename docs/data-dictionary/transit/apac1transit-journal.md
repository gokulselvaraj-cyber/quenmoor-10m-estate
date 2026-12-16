# Apac1Transit Journal

The apac1transit journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1transit journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Finance team.
