# Emea1Inland Document

The nightly batch picks up open emea1inland document records and carries them into the bordereau extract.
Every change to a emea1inland document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 10 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| priority | int | 3 |
| voyage ref | str | 16 |
| status code | code | 3 |
| contact email | str | 80 |

Owner: Finance team.
