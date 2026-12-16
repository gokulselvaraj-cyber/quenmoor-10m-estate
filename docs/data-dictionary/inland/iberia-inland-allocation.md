# Iberia Inland Allocation

Every change to a iberia inland allocation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia inland allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| insured name | str | 60 |
| created by | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| cargo class | code | 4 |

Owner: Operations team.
