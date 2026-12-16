# Apac Offshore Document

Finance reconciles the apac offshore document totals against the ledger at the end of each period.
The nightly batch picks up open apac offshore document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |
| sum insured | dec | 15 |

Owner: Underwriting team.
