# Gulf Liability Accumulation

Every change to a gulf liability accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf liability accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| created by | str | 12 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
