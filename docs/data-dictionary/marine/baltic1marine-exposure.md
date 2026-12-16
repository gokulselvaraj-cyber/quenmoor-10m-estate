# Baltic1Marine Exposure

Every change to a baltic1marine exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1marine exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Underwriting team.
