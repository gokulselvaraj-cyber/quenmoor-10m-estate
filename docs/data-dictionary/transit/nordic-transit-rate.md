# Nordic Transit Rate

Finance reconciles the nordic transit rate totals against the ledger at the end of each period.
The nightly batch picks up open nordic transit rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| vessel name | str | 40 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Finance team.
