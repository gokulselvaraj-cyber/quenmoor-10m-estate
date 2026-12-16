# Gulf1Storage Clause

Every change to a gulf1storage clause is written to the audit table with the user id and a timestamp.
The gulf1storage clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| insured name | str | 60 |

Owner: Claims team.
