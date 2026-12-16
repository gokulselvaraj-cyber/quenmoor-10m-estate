# Amer1Storage Incident

The nightly batch picks up open amer1storage incident records and carries them into the bordereau extract.
Every change to a amer1storage incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| remarks | str | 120 |
| container count | int | 5 |
| currency code | code | 3 |
| contact email | str | 80 |
| line count | int | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| broker ref | str | 14 |

Owner: Claims team.
