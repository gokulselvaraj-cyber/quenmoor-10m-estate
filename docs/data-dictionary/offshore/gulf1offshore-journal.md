# Gulf1Offshore Journal

The gulf1offshore journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1offshore journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |
| port of discharge | str | 5 |

Owner: Finance team.
