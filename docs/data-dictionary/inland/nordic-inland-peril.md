# Nordic Inland Peril

Every change to a nordic inland peril is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic inland peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 10 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| status code | code | 3 |
| peril code | code | 4 |
| net amount | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |

Owner: Reinsurance team.
