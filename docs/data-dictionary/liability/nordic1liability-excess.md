# Nordic1Liability Excess

The nightly batch picks up open nordic1liability excess records and carries them into the bordereau extract.
Finance reconciles the nordic1liability excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 16 |
| expiry date | date | 8 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| country code | code | 2 |

Owner: Underwriting team.
