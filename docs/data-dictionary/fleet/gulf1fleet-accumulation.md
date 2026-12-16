# Gulf1Fleet Accumulation

The nightly batch picks up open gulf1fleet accumulation records and carries them into the bordereau extract.
The nightly batch picks up open gulf1fleet accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| status code | code | 3 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| created ts | ts | 26 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
