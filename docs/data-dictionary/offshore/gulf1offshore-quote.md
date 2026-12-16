# Gulf1Offshore Quote

Finance reconciles the gulf1offshore quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1offshore quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| settlement date | date | 8 |

Owner: Reinsurance team.
