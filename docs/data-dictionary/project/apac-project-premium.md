# Apac Project Premium

Finance reconciles the apac project premium totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac project premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| rate pct | dec | 7 |
| quantity | int | 9 |

Owner: Claims team.
