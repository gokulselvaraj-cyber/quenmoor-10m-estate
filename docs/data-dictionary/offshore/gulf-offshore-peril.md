# Gulf Offshore Peril

The gulf offshore peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf offshore peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| quantity | int | 9 |
| status code | code | 3 |
| created by | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |

Owner: Underwriting team.
