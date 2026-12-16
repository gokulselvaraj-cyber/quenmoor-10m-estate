# Amer1Fleet Journal

The nightly batch picks up open amer1fleet journal records and carries them into the bordereau extract.
Every change to a amer1fleet journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 16 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| quantity | int | 9 |

Owner: Operations team.
