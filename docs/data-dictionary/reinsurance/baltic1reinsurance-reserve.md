# Baltic1Reinsurance Reserve

Every change to a baltic1reinsurance reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1reinsurance reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 10 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Operations team.
