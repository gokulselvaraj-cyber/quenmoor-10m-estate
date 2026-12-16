# Nordic1Transit Ledger

The nightly batch picks up open nordic1transit ledger records and carries them into the bordereau extract.
The nightly batch picks up open nordic1transit ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| settlement date | date | 8 |
| status code | code | 3 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |

Owner: Operations team.
