# Apac Offshore Treaty

Finance reconciles the apac offshore treaty totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac offshore treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 10 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| priority | int | 3 |
| effective date | date | 8 |
| country code | code | 2 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Operations team.
