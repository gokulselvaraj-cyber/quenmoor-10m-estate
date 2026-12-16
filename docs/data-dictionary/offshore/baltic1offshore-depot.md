# Baltic1Offshore Depot

Every change to a baltic1offshore depot is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1offshore depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Claims team.
