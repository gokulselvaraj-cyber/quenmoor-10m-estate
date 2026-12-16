# Iberia Hull Warranty

Underwriting authority limits apply to the iberia hull warranty; amounts above the limit go to a referral queue.
Finance reconciles the iberia hull warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 12 |
| rate pct | dec | 7 |
| container count | int | 5 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Claims team.
