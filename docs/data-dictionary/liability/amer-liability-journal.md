# Amer Liability Journal

The nightly batch picks up open amer liability journal records and carries them into the bordereau extract.
Every change to a amer liability journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| priority | int | 3 |
| currency code | code | 3 |
| effective date | date | 8 |
| port of loading | str | 5 |
| contact email | str | 80 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Underwriting team.
