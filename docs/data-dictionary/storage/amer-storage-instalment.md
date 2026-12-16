# Amer Storage Instalment

Every change to a amer storage instalment is written to the audit table with the user id and a timestamp.
The amer storage instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Finance team.
