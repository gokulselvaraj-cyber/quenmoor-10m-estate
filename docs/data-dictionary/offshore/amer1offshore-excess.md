# Amer1Offshore Excess

Every change to a amer1offshore excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1offshore excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 12 |
| insured name | str | 60 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| priority | int | 3 |
| quantity | int | 9 |

Owner: Claims team.
