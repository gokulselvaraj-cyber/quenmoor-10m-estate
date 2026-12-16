# Emea Fleet Allocation

Every change to a emea fleet allocation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea fleet allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 12 |
| created by | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| priority | int | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Reinsurance team.
