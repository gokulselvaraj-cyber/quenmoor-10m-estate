# Storage Inspection

Finance reconciles the storage inspection totals against the ledger at the end of each period.
The nightly batch picks up open storage inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.
