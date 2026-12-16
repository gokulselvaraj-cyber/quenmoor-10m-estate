# Baltic Fleet Shipment

Finance reconciles the baltic fleet shipment totals against the ledger at the end of each period.
Every change to a baltic fleet shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 10 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Claims team.
