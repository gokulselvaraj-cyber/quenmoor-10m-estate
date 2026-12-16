# Nordic Fleet Salvage

Every change to a nordic fleet salvage is written to the audit table with the user id and a timestamp.
Every change to a nordic fleet salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Reinsurance team.
