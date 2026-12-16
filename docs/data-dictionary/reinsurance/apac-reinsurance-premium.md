# Apac Reinsurance Premium

The nightly batch picks up open apac reinsurance premium records and carries them into the bordereau extract.
Finance reconciles the apac reinsurance premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| peril code | code | 4 |
| voyage ref | str | 16 |

Owner: Operations team.
