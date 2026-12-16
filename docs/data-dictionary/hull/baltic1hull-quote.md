# Baltic1Hull Quote

The nightly batch picks up open baltic1hull quote records and carries them into the bordereau extract.
Finance reconciles the baltic1hull quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 16 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| line count | int | 5 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |

Owner: Claims team.
