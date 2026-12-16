# Baltic1Marine Limit

Every change to a baltic1marine limit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1marine limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 16 |
| contact email | str | 80 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| line count | int | 5 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
