# Iberia1Liability Rate

Underwriting authority limits apply to the iberia1liability rate; amounts above the limit go to a referral queue.
Finance reconciles the iberia1liability rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 16 |
| created by | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| deductible amount | dec | 15 |

Owner: Claims team.
