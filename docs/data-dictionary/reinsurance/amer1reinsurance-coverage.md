# Amer1Reinsurance Coverage

The nightly batch picks up open amer1reinsurance coverage records and carries them into the bordereau extract.
Every change to a amer1reinsurance coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 16 |
| cargo class | code | 4 |
| priority | int | 3 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| line count | int | 5 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
