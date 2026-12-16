# Gulf1Marine Container

Underwriting authority limits apply to the gulf1marine container; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1marine container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| remarks | str | 120 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Finance team.
