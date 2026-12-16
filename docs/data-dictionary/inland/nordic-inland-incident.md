# Nordic Inland Incident

The nightly batch picks up open nordic inland incident records and carries them into the bordereau extract.
Finance reconciles the nordic inland incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 16 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| approved flag | bool | 1 |
| line count | int | 5 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Underwriting team.
