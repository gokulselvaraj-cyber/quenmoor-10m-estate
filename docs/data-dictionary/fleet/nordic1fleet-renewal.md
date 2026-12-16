# Nordic1Fleet Renewal

The nightly batch picks up open nordic1fleet renewal records and carries them into the bordereau extract.
Finance reconciles the nordic1fleet renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 16 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| line count | int | 5 |

Owner: Operations team.
