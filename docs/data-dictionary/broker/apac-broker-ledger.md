# Apac Broker Ledger

Finance reconciles the apac broker ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac broker ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Operations team.
