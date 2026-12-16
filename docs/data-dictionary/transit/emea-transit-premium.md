# Emea Transit Premium

The nightly batch picks up open emea transit premium records and carries them into the bordereau extract.
Finance reconciles the emea transit premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 16 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| priority | int | 3 |
| deductible amount | dec | 15 |

Owner: Operations team.
