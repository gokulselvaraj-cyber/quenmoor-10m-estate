# Levant Broker Ledger

Underwriting authority limits apply to the levant broker ledger; amounts above the limit go to a referral queue.
Every change to a levant broker ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 10 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| quantity | int | 9 |
| insured name | str | 60 |

Owner: Operations team.
