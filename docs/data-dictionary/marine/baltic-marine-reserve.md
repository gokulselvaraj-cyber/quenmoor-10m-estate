# Baltic Marine Reserve

Finance reconciles the baltic marine reserve totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic marine reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 16 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| status code | code | 3 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| expiry date | date | 8 |

Owner: Claims team.
