# Iberia Inland Statement

Every change to a iberia inland statement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia inland statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 10 |
| contact email | str | 80 |
| settlement date | date | 8 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Underwriting team.
