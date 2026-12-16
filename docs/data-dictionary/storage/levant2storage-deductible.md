# Levant2Storage Deductible

Every change to a levant2storage deductible is written to the audit table with the user id and a timestamp.
The levant2storage deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Finance team.
