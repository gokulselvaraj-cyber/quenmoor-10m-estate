# Iberia1Offshore Certificate

Every change to a iberia1offshore certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1offshore certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 10 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Claims team.
