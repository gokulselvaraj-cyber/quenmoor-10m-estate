# Gulf1Cargo Cession

The nightly batch picks up open gulf1cargo cession records and carries them into the bordereau extract.
Finance reconciles the gulf1cargo cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| updated ts | ts | 26 |
| priority | int | 3 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| currency code | code | 3 |
| sum insured | dec | 15 |

Owner: Claims team.
