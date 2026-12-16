# Baltic1Hull Peril

Every change to a baltic1hull peril is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1hull peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
