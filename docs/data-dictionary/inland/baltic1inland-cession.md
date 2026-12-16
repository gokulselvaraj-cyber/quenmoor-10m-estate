# Baltic1Inland Cession

The baltic1inland cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1inland cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| created by | str | 12 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
