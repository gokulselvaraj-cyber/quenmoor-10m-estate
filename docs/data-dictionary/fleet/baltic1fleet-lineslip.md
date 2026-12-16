# Baltic1Fleet Lineslip

Finance reconciles the baltic1fleet lineslip totals against the ledger at the end of each period.
The nightly batch picks up open baltic1fleet lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Underwriting team.
