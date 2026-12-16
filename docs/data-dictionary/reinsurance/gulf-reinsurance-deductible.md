# Gulf Reinsurance Deductible

The gulf reinsurance deductible is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf reinsurance deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| currency code | code | 3 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Claims team.
