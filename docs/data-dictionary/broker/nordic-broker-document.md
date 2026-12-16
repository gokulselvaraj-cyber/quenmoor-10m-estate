# Nordic Broker Document

Every change to a nordic broker document is written to the audit table with the user id and a timestamp.
The nordic broker document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 16 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| peril code | code | 4 |
| container count | int | 5 |
| settlement date | date | 8 |
| status code | code | 3 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Claims team.
