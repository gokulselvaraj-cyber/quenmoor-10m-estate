# Nordic1Project Claim

The nordic1project claim is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1project claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| priority | int | 3 |
| created ts | ts | 26 |
| contact email | str | 80 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Underwriting team.
