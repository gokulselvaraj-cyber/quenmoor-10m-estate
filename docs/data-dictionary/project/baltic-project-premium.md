# Baltic Project Premium

The baltic project premium is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic project premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| updated ts | ts | 26 |
| line count | int | 5 |
| broker ref | str | 14 |
| status code | code | 3 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |

Owner: Underwriting team.
