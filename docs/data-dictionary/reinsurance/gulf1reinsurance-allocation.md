# Gulf1Reinsurance Allocation

The nightly batch picks up open gulf1reinsurance allocation records and carries them into the bordereau extract.
Every change to a gulf1reinsurance allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| priority | int | 3 |

Owner: Reinsurance team.
