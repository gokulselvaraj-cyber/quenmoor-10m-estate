# Apac1Cargo Recovery

Underwriting authority limits apply to the apac1cargo recovery; amounts above the limit go to a referral queue.
The apac1cargo recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| expiry date | date | 8 |
| priority | int | 3 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| sum insured | dec | 15 |

Owner: Finance team.
