# Apac1Transit Reserve

Finance reconciles the apac1transit reserve totals against the ledger at the end of each period.
The nightly batch picks up open apac1transit reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.
