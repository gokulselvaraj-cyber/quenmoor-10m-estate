# Amer1Offshore Peril

Every change to a amer1offshore peril is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1offshore peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 12 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| insured name | str | 60 |
| status code | code | 3 |
| peril code | code | 4 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Underwriting team.
