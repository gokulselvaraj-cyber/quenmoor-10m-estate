# Amer1Storage Surveyor

The nightly batch picks up open amer1storage surveyor records and carries them into the bordereau extract.
Finance reconciles the amer1storage surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 10 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| created ts | ts | 26 |
| priority | int | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
