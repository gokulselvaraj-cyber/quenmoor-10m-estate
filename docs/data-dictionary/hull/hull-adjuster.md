# Hull Adjuster

Underwriting authority limits apply to the hull adjuster; amounts above the limit go to a referral queue.
Finance reconciles the hull adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 16 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| created by | str | 12 |
| broker ref | str | 14 |
| priority | int | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| quantity | int | 9 |

Owner: Underwriting team.
