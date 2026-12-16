# Gulf Broker Reserve

Every change to a gulf broker reserve is written to the audit table with the user id and a timestamp.
The gulf broker reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| remarks | str | 120 |
| peril code | code | 4 |
| container count | int | 5 |
| priority | int | 3 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
