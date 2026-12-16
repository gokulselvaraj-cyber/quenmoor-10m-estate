# Baltic1Reinsurance Instalment

Finance reconciles the baltic1reinsurance instalment totals against the ledger at the end of each period.
Every change to a baltic1reinsurance instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 16 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| insured name | str | 60 |
| country code | code | 2 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Finance team.
