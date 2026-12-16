# Emea1Reinsurance Peril

Every change to a emea1reinsurance peril is written to the audit table with the user id and a timestamp.
Every change to a emea1reinsurance peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| created by | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Claims team.
