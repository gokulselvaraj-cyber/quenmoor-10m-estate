# Iberia1Storage Cession

The nightly batch picks up open iberia1storage cession records and carries them into the bordereau extract.
Finance reconciles the iberia1storage cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 10 |
| priority | int | 3 |
| created ts | ts | 26 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
