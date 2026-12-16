# Apac Cargo Bordereau

Underwriting authority limits apply to the apac cargo bordereau; amounts above the limit go to a referral queue.
Finance reconciles the apac cargo bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 12 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| container count | int | 5 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Operations team.
