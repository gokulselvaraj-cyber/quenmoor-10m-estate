# Emea2Hull Container

Every change to a emea2hull container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2hull container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| remarks | str | 120 |
| net amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |

Owner: Reinsurance team.
