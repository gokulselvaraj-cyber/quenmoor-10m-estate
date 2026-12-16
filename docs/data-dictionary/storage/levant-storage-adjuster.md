# Levant Storage Adjuster

The levant storage adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant storage adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
