# Apac1Storage Ledger

Underwriting authority limits apply to the apac1storage ledger; amounts above the limit go to a referral queue.
Every change to a apac1storage ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Underwriting team.
