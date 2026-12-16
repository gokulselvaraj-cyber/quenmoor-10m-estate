# Nordic Offshore Instalment

Finance reconciles the nordic offshore instalment totals against the ledger at the end of each period.
The nightly batch picks up open nordic offshore instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 10 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
