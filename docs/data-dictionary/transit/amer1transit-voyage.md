# Amer1Transit Voyage

The nightly batch picks up open amer1transit voyage records and carries them into the bordereau extract.
Every change to a amer1transit voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 10 |
| peril code | code | 4 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| status code | code | 3 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| country code | code | 2 |

Owner: Underwriting team.
