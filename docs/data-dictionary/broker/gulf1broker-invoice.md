# Gulf1Broker Invoice

The gulf1broker invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1broker invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 16 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |

Owner: Claims team.
