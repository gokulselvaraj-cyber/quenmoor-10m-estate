# Levant2Marine Endorsement

Finance reconciles the levant2marine endorsement totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2marine endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 16 |
| line count | int | 5 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| container count | int | 5 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Operations team.
