# Iberia Cargo Coverage

The nightly batch picks up open iberia cargo coverage records and carries them into the bordereau extract.
Finance reconciles the iberia cargo coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 10 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| priority | int | 3 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
