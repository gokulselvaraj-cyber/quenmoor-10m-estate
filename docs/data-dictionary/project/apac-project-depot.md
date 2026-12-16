# Apac Project Depot

Underwriting authority limits apply to the apac project depot; amounts above the limit go to a referral queue.
The apac project depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| status code | code | 3 |
| broker ref | str | 14 |
| peril code | code | 4 |
| currency code | code | 3 |
| created ts | ts | 26 |
| insured name | str | 60 |

Owner: Finance team.
