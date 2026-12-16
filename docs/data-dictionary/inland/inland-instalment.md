# Inland Instalment

Every change to a inland instalment is written to the audit table with the user id and a timestamp.
The inland instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
