# Baltic1Project Cancellation

Every change to a baltic1project cancellation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1project cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| created by | str | 12 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| broker ref | str | 14 |

Owner: Finance team.
