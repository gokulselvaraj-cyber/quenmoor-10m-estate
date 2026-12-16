# Baltic1Cargo Accumulation

Every change to a baltic1cargo accumulation is written to the audit table with the user id and a timestamp.
Every change to a baltic1cargo accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| insured name | str | 60 |
| net amount | dec | 15 |
| line count | int | 5 |
| currency code | code | 3 |
| country code | code | 2 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Claims team.
