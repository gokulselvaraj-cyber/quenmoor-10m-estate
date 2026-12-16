# Gulf1Reinsurance Warranty

The nightly batch picks up open gulf1reinsurance warranty records and carries them into the bordereau extract.
Finance reconciles the gulf1reinsurance warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 16 |
| line count | int | 5 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| expiry date | date | 8 |
| priority | int | 3 |
| sum insured | dec | 15 |
| remarks | str | 120 |

Owner: Underwriting team.
