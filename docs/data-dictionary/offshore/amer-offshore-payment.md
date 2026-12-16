# Amer Offshore Payment

Underwriting authority limits apply to the amer offshore payment; amounts above the limit go to a referral queue.
Finance reconciles the amer offshore payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 12 |
| insured name | str | 60 |
| contact email | str | 80 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
