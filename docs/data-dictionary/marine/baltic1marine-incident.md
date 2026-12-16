# Baltic1Marine Incident

Underwriting authority limits apply to the baltic1marine incident; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1marine incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 16 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| country code | code | 2 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| container count | int | 5 |
| line count | int | 5 |

Owner: Finance team.
