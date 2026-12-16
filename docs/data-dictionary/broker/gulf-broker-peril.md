# Gulf Broker Peril

The gulf broker peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf broker peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| remarks | str | 120 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| priority | int | 3 |

Owner: Operations team.
