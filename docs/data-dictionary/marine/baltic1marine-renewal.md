# Baltic1Marine Renewal

The baltic1marine renewal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1marine renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| status code | code | 3 |
| net amount | dec | 15 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Finance team.
