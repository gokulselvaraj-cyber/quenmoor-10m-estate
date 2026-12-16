# Levant Transit Ledger

Underwriting authority limits apply to the levant transit ledger; amounts above the limit go to a referral queue.
Every change to a levant transit ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 10 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| contact email | str | 80 |
| line count | int | 5 |

Owner: Finance team.
