# Apac1Project Ledger

Underwriting authority limits apply to the apac1project ledger; amounts above the limit go to a referral queue.
Every change to a apac1project ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Operations team.
