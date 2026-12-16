# Gulf Inland Renewal

Every change to a gulf inland renewal is written to the audit table with the user id and a timestamp.
The gulf inland renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 10 |
| treaty ref | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| peril code | code | 4 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Underwriting team.
