# Amer Offshore Excess

Every change to a amer offshore excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer offshore excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| container count | int | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Operations team.
