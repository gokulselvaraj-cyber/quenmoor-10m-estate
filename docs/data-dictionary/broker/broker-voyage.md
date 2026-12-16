# Broker Voyage

The nightly batch picks up open broker voyage records and carries them into the bordereau extract.
The nightly batch picks up open broker voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Finance team.
