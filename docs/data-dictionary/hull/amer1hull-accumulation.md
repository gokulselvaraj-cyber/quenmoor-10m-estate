# Amer1Hull Accumulation

The nightly batch picks up open amer1hull accumulation records and carries them into the bordereau extract.
Every change to a amer1hull accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| cargo class | code | 4 |
| status code | code | 3 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Operations team.
