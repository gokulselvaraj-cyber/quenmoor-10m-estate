# Nordic1Broker Allocation

Every change to a nordic1broker allocation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1broker allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| country code | code | 2 |

Owner: Finance team.
