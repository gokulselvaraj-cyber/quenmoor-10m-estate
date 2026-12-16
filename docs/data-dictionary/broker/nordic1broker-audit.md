# Nordic1Broker Audit

Underwriting authority limits apply to the nordic1broker audit; amounts above the limit go to a referral queue.
Every change to a nordic1broker audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| insured name | str | 60 |
| port of loading | str | 5 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Finance team.
