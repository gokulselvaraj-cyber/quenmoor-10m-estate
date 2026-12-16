# Baltic1Cargo Endorsement

Finance reconciles the baltic1cargo endorsement totals against the ledger at the end of each period.
Every change to a baltic1cargo endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 10 |
| currency code | code | 3 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| country code | code | 2 |
| cargo class | code | 4 |

Owner: Claims team.
