# Emea Liability Invoice

Every change to a emea liability invoice is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea liability invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| line count | int | 5 |
| expiry date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Underwriting team.
