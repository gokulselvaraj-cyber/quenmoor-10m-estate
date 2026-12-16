# Nordic1Hull Peril

Underwriting authority limits apply to the nordic1hull peril; amounts above the limit go to a referral queue.
Finance reconciles the nordic1hull peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| country code | code | 2 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| container count | int | 5 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |

Owner: Operations team.
