# Amer1Cargo Warranty

Every change to a amer1cargo warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1cargo warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 10 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Operations team.
