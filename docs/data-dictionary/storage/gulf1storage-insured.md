# Gulf1Storage Insured

The gulf1storage insured is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1storage insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 16 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| status code | code | 3 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
