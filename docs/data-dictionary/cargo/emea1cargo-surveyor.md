# Emea1Cargo Surveyor

The emea1cargo surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1cargo surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| status code | code | 3 |
| net amount | dec | 15 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Finance team.
