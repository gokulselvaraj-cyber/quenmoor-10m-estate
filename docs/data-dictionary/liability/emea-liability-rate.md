# Emea Liability Rate

Underwriting authority limits apply to the emea liability rate; amounts above the limit go to a referral queue.
Finance reconciles the emea liability rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 10 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Operations team.
