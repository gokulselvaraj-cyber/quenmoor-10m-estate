# Baltic Fleet Route

Underwriting authority limits apply to the baltic fleet route; amounts above the limit go to a referral queue.
Every change to a baltic fleet route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| remarks | str | 120 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| country code | code | 2 |
| created by | str | 12 |
| insured name | str | 60 |

Owner: Underwriting team.
