# Amer1Marine Allocation

Underwriting authority limits apply to the amer1marine allocation; amounts above the limit go to a referral queue.
Every change to a amer1marine allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| created by | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
