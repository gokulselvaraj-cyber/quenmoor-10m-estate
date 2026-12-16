# Baltic1Offshore Vessel

Every change to a baltic1offshore vessel is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1offshore vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 12 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Claims team.
