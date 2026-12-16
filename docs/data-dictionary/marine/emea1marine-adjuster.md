# Emea1Marine Adjuster

The nightly batch picks up open emea1marine adjuster records and carries them into the bordereau extract.
Every change to a emea1marine adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| country code | code | 2 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
