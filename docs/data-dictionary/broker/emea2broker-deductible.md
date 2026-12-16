# Emea2Broker Deductible

Every change to a emea2broker deductible is written to the audit table with the user id and a timestamp.
The emea2broker deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 16 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| vessel name | str | 40 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
