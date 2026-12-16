# Baltic1Fleet Statement

The nightly batch picks up open baltic1fleet statement records and carries them into the bordereau extract.
Finance reconciles the baltic1fleet statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| created by | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| insured name | str | 60 |

Owner: Operations team.
