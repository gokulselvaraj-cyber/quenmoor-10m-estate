# Baltic1Marine Settlement

The nightly batch picks up open baltic1marine settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1marine settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 16 |
| created by | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
