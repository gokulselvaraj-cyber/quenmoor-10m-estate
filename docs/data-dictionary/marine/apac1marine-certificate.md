# Apac1Marine Certificate

The apac1marine certificate is created when the broker binds cover and is closed once the final settlement is posted.
The apac1marine certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
