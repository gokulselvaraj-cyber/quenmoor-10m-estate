# Iberia Marine Invoice

Finance reconciles the iberia marine invoice totals against the ledger at the end of each period.
The nightly batch picks up open iberia marine invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 12 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Operations team.
