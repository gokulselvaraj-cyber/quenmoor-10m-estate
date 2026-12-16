# Gulf Reinsurance Voyage

The nightly batch picks up open gulf reinsurance voyage records and carries them into the bordereau extract.
Every change to a gulf reinsurance voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 16 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Finance team.
