# Iberia Inland Treaty

Underwriting authority limits apply to the iberia inland treaty; amounts above the limit go to a referral queue.
Every change to a iberia inland treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 10 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Operations team.
