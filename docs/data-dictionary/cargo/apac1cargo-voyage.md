# Apac1Cargo Voyage

The nightly batch picks up open apac1cargo voyage records and carries them into the bordereau extract.
The nightly batch picks up open apac1cargo voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| remarks | str | 120 |
| cargo class | code | 4 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
