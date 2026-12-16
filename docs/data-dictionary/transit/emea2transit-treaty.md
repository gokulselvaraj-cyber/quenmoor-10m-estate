# Emea2Transit Treaty

Every change to a emea2transit treaty is written to the audit table with the user id and a timestamp.
The emea2transit treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 16 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| container count | int | 5 |
| vessel name | str | 40 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Claims team.
