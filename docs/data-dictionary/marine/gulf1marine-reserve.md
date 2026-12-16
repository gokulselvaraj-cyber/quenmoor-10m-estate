# Gulf1Marine Reserve

Finance reconciles the gulf1marine reserve totals against the ledger at the end of each period.
Every change to a gulf1marine reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 10 |
| created by | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| quantity | int | 9 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Claims team.
