# Amer Storage Premium

Finance reconciles the amer storage premium totals against the ledger at the end of each period.
The nightly batch picks up open amer storage premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 10 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Operations team.
