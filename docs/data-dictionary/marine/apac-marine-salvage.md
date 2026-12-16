# Apac Marine Salvage

Every change to a apac marine salvage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac marine salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 10 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| updated ts | ts | 26 |

Owner: Underwriting team.
