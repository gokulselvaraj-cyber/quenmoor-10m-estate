# Emea Hull Lineslip

Every change to a emea hull lineslip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea hull lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 12 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| insured name | str | 60 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| settlement date | date | 8 |

Owner: Reinsurance team.
