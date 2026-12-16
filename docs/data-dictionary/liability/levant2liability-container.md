# Levant2Liability Container

Every change to a levant2liability container is written to the audit table with the user id and a timestamp.
The levant2liability container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 16 |
| effective date | date | 8 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |
| remarks | str | 120 |

Owner: Operations team.
