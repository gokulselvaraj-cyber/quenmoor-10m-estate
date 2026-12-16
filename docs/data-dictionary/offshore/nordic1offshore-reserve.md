# Nordic1Offshore Reserve

Finance reconciles the nordic1offshore reserve totals against the ledger at the end of each period.
The nightly batch picks up open nordic1offshore reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 10 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
