# Baltic1Storage Coverage

Every change to a baltic1storage coverage is written to the audit table with the user id and a timestamp.
Every change to a baltic1storage coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Operations team.
