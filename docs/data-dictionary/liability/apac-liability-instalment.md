# Apac Liability Instalment

The nightly batch picks up open apac liability instalment records and carries them into the bordereau extract.
Every change to a apac liability instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 16 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| created by | str | 12 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |

Owner: Operations team.
