# Iberia Cargo Warranty

Underwriting authority limits apply to the iberia cargo warranty; amounts above the limit go to a referral queue.
Every change to a iberia cargo warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| quantity | int | 9 |
| effective date | date | 8 |
| port of loading | str | 5 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Reinsurance team.
