# Gulf1Transit Reconciliation

The nightly batch picks up open gulf1transit reconciliation records and carries them into the bordereau extract.
Finance reconciles the gulf1transit reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 12 |
| lien flag | bool | 1 |
| status code | code | 3 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |

Owner: Claims team.
