# Nordic1Storage Peril

Every change to a nordic1storage peril is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1storage peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |

Owner: Operations team.
