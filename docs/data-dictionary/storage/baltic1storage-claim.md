# Baltic1Storage Claim

Every change to a baltic1storage claim is written to the audit table with the user id and a timestamp.
The baltic1storage claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| quantity | int | 9 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Underwriting team.
