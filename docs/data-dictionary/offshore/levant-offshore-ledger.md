# Levant Offshore Ledger

Underwriting authority limits apply to the levant offshore ledger; amounts above the limit go to a referral queue.
Every change to a levant offshore ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| line count | int | 5 |
| treaty ref | str | 12 |
| broker ref | str | 14 |

Owner: Claims team.
