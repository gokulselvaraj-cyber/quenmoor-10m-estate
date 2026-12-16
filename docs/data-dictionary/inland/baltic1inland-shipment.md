# Baltic1Inland Shipment

Every change to a baltic1inland shipment is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1inland shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 10 |
| approved flag | bool | 1 |
| country code | code | 2 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| currency code | code | 3 |
| priority | int | 3 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Underwriting team.
