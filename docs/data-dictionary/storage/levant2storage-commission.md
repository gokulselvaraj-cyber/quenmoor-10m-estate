# Levant2Storage Commission

Underwriting authority limits apply to the levant2storage commission; amounts above the limit go to a referral queue.
Finance reconciles the levant2storage commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 12 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Claims team.
