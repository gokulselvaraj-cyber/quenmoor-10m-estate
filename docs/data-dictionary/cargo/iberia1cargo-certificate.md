# Iberia1Cargo Certificate

Finance reconciles the iberia1cargo certificate totals against the ledger at the end of each period.
The nightly batch picks up open iberia1cargo certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 10 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| quantity | int | 9 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
