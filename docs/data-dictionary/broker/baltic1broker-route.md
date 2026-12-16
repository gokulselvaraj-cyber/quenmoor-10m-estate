# Baltic1Broker Route

Every change to a baltic1broker route is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1broker route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| contact email | str | 80 |
| settlement date | date | 8 |

Owner: Claims team.
