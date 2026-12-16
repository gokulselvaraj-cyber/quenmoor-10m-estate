# Baltic Storage Peril

Every change to a baltic storage peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic storage peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 10 |
| remarks | str | 120 |
| status code | code | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| container count | int | 5 |
| insured name | str | 60 |
| tax amount | dec | 13 |

Owner: Operations team.
