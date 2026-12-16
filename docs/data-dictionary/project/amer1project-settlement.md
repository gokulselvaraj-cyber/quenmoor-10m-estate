# Amer1Project Settlement

The nightly batch picks up open amer1project settlement records and carries them into the bordereau extract.
Every change to a amer1project settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| container count | int | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Finance team.
