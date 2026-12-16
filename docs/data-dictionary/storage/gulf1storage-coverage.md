# Gulf1Storage Coverage

Every change to a gulf1storage coverage is written to the audit table with the user id and a timestamp.
Every change to a gulf1storage coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 12 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| contact email | str | 80 |
| status code | code | 3 |
| container count | int | 5 |
| created ts | ts | 26 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Finance team.
