# Emea Project Allocation

Underwriting authority limits apply to the emea project allocation; amounts above the limit go to a referral queue.
Every change to a emea project allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 10 |
| quantity | int | 9 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| contact email | str | 80 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Finance team.
