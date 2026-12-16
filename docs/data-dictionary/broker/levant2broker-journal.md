# Levant2Broker Journal

Every change to a levant2broker journal is written to the audit table with the user id and a timestamp.
The levant2broker journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| country code | code | 2 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| priority | int | 3 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
