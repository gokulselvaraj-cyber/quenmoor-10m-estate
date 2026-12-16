# Nordic1Storage Statement

The nordic1storage statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1storage statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 16 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| created by | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Operations team.
