# Iberia1Inland Vessel

Underwriting authority limits apply to the iberia1inland vessel; amounts above the limit go to a referral queue.
Finance reconciles the iberia1inland vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| country code | code | 2 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |

Owner: Claims team.
