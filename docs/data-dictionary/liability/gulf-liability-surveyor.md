# Gulf Liability Surveyor

Every change to a gulf liability surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf liability surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 16 |
| line count | int | 5 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| country code | code | 2 |
| container count | int | 5 |

Owner: Reinsurance team.
