# Apac1Inland Peril

The apac1inland peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1inland peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |

Owner: Claims team.
