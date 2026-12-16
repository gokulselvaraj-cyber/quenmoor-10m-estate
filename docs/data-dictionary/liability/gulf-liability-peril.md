# Gulf Liability Peril

Every change to a gulf liability peril is written to the audit table with the user id and a timestamp.
The gulf liability peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 10 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Claims team.
