# Nordic Transit Currency

Every change to a nordic transit currency is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic transit currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| country code | code | 2 |
| container count | int | 5 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| priority | int | 3 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Finance team.
