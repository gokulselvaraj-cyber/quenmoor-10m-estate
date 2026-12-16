# Gulf Inland Settlement

The nightly batch picks up open gulf inland settlement records and carries them into the bordereau extract.
Finance reconciles the gulf inland settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 10 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
