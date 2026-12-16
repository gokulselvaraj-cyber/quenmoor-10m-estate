# Emea1Offshore Limit

Every change to a emea1offshore limit is written to the audit table with the user id and a timestamp.
The emea1offshore limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 10 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Finance team.
