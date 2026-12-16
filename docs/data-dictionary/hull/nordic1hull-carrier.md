# Nordic1Hull Carrier

Finance reconciles the nordic1hull carrier totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1hull carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 10 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Underwriting team.
