# Apac1Broker Retrocession

Finance reconciles the apac1broker retrocession totals against the ledger at the end of each period.
The nightly batch picks up open apac1broker retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| contact email | str | 80 |

Owner: Reinsurance team.
