# Gulf1Transit Hold

Finance reconciles the gulf1transit hold totals against the ledger at the end of each period.
The nightly batch picks up open gulf1transit hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |
| cargo class | code | 4 |
| status code | code | 3 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
