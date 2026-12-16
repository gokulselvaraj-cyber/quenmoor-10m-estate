# Iberia1Cargo Allocation

The nightly batch picks up open iberia1cargo allocation records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1cargo allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |

Owner: Underwriting team.
