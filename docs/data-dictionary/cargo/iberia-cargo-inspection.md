# Iberia Cargo Inspection

Every change to a iberia cargo inspection is written to the audit table with the user id and a timestamp.
Every change to a iberia cargo inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 10 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| insured name | str | 60 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| status code | code | 3 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| vessel name | str | 40 |

Owner: Finance team.
