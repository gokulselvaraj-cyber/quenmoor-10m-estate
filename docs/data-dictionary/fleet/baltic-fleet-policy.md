# Baltic Fleet Policy

Underwriting authority limits apply to the baltic fleet policy; amounts above the limit go to a referral queue.
Every change to a baltic fleet policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
