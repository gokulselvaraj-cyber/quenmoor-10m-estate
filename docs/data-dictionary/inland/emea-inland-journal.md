# Emea Inland Journal

The nightly batch picks up open emea inland journal records and carries them into the bordereau extract.
Every change to a emea inland journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| container count | int | 5 |
| broker ref | str | 14 |
| line count | int | 5 |
| port of loading | str | 5 |
| country code | code | 2 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Finance team.
