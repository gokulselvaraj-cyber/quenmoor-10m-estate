# Baltic1Fleet Endorsement

The nightly batch picks up open baltic1fleet endorsement records and carries them into the bordereau extract.
Every change to a baltic1fleet endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 16 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| priority | int | 3 |
| port of loading | str | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Underwriting team.
