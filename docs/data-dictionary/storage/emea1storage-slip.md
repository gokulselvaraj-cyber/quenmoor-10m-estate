# Emea1Storage Slip

The emea1storage slip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1storage slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |

Owner: Claims team.
