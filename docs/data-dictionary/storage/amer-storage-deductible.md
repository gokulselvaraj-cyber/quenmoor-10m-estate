# Amer Storage Deductible

Every change to a amer storage deductible is written to the audit table with the user id and a timestamp.
The amer storage deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| created by | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Underwriting team.
