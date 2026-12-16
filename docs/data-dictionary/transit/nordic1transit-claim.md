# Nordic1Transit Claim

Every change to a nordic1transit claim is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1transit claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| country code | code | 2 |
| status code | code | 3 |

Owner: Finance team.
