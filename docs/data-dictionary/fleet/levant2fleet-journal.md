# Levant2Fleet Journal

The levant2fleet journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2fleet journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 16 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Finance team.
