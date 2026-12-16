# Nordic Transit Treaty

Every change to a nordic transit treaty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic transit treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Claims team.
