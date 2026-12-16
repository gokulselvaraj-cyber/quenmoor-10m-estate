# Amer Broker Rate

Underwriting authority limits apply to the amer broker rate; amounts above the limit go to a referral queue.
Finance reconciles the amer broker rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 12 |
| quantity | int | 9 |
| priority | int | 3 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |

Owner: Reinsurance team.
