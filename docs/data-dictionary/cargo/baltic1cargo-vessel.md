# Baltic1Cargo Vessel

Every change to a baltic1cargo vessel is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1cargo vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| country code | code | 2 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| line count | int | 5 |
| port of loading | str | 5 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Finance team.
