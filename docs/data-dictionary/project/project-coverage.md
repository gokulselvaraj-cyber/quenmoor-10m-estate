# Project Coverage

Underwriting authority limits apply to the project coverage; amounts above the limit go to a referral queue.
Finance reconciles the project coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| status code | code | 3 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
