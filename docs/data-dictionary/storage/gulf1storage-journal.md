# Gulf1Storage Journal

The gulf1storage journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1storage journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| line count | int | 5 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Operations team.
