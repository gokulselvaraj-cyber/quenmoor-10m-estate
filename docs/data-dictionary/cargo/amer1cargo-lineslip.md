# Amer1Cargo Lineslip

The nightly batch picks up open amer1cargo lineslip records and carries them into the bordereau extract.
The nightly batch picks up open amer1cargo lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 16 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Finance team.
