# Nordic1Hull Quote

Every change to a nordic1hull quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1hull quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| quantity | int | 9 |
| country code | code | 2 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |

Owner: Underwriting team.
