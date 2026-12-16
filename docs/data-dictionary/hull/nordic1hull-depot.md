# Nordic1Hull Depot

The nightly batch picks up open nordic1hull depot records and carries them into the bordereau extract.
Every change to a nordic1hull depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| container count | int | 5 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
