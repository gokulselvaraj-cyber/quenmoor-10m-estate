# Baltic1Cargo Renewal

The nightly batch picks up open baltic1cargo renewal records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1cargo renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 10 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| effective date | date | 8 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Operations team.
