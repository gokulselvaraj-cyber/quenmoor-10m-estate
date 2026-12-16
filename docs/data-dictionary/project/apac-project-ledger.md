# Apac Project Ledger

Underwriting authority limits apply to the apac project ledger; amounts above the limit go to a referral queue.
Every change to a apac project ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 10 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| broker ref | str | 14 |
| currency code | code | 3 |
| priority | int | 3 |
| vessel name | str | 40 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Finance team.
