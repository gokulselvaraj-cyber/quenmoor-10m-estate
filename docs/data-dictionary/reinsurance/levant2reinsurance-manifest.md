# Levant2Reinsurance Manifest

The levant2reinsurance manifest is created when the broker binds cover and is closed once the final settlement is posted.
The levant2reinsurance manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 12 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| insured name | str | 60 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Finance team.
