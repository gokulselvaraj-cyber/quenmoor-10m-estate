# Nordic1Project Quote

The nightly batch picks up open nordic1project quote records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1project quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 10 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| status code | code | 3 |
| effective date | date | 8 |
| line count | int | 5 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Finance team.
