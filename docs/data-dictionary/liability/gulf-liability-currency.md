# Gulf Liability Currency

The nightly batch picks up open gulf liability currency records and carries them into the bordereau extract.
Every change to a gulf liability currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Underwriting team.
