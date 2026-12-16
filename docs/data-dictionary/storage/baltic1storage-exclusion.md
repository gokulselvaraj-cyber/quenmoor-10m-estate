# Baltic1Storage Exclusion

The baltic1storage exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1storage exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| contact email | str | 80 |
| priority | int | 3 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
