# Emea1Fleet Carrier

The emea1fleet carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1fleet carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 12 |
| created ts | ts | 26 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| status code | code | 3 |
| broker ref | str | 14 |

Owner: Claims team.
