# Nordic1Broker Carrier

Finance reconciles the nordic1broker carrier totals against the ledger at the end of each period.
Every change to a nordic1broker carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| container count | int | 5 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
