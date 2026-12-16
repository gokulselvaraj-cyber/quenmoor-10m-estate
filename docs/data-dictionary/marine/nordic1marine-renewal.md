# Nordic1Marine Renewal

Underwriting authority limits apply to the nordic1marine renewal; amounts above the limit go to a referral queue.
The nordic1marine renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| port of loading | str | 5 |
| tax amount | dec | 13 |

Owner: Underwriting team.
