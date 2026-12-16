# Gulf Reinsurance Commission

The nightly batch picks up open gulf reinsurance commission records and carries them into the bordereau extract.
Finance reconciles the gulf reinsurance commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| priority | int | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Finance team.
