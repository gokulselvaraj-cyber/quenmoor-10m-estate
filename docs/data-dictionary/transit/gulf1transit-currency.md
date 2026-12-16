# Gulf1Transit Currency

The nightly batch picks up open gulf1transit currency records and carries them into the bordereau extract.
Every change to a gulf1transit currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| insured name | str | 60 |
| priority | int | 3 |
| status code | code | 3 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
