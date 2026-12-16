# Nordic1Transit Cession

Finance reconciles the nordic1transit cession totals against the ledger at the end of each period.
The nightly batch picks up open nordic1transit cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 10 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| priority | int | 3 |
| peril code | code | 4 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Reinsurance team.
