# Baltic1Marine Container

Every change to a baltic1marine container is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1marine container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 16 |
| gross amount | dec | 15 |
| created by | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |

Owner: Finance team.
