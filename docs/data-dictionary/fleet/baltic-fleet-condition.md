# Baltic Fleet Condition

Every change to a baltic fleet condition is written to the audit table with the user id and a timestamp.
Every change to a baltic fleet condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 16 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| port of loading | str | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |

Owner: Reinsurance team.
