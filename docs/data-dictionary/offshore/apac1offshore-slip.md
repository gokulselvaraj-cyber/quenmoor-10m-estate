# Apac1Offshore Slip

The apac1offshore slip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1offshore slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| contact email | str | 80 |
| status code | code | 3 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |

Owner: Underwriting team.
