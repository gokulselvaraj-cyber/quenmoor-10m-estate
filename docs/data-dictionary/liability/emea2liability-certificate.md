# Emea2Liability Certificate

Every change to a emea2liability certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2liability certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |

Owner: Finance team.
