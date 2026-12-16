# Gulf1Hull Recovery

Underwriting authority limits apply to the gulf1hull recovery; amounts above the limit go to a referral queue.
Finance reconciles the gulf1hull recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 10 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| vessel name | str | 40 |
| contact email | str | 80 |
| settlement date | date | 8 |
| tax amount | dec | 13 |

Owner: Underwriting team.
