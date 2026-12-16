# Gulf Broker Lineslip

Every change to a gulf broker lineslip is written to the audit table with the user id and a timestamp.
The gulf broker lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 16 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| settlement date | date | 8 |
| created by | str | 12 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Finance team.
