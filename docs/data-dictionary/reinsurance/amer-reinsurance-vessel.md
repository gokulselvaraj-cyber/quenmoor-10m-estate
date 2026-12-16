# Amer Reinsurance Vessel

Every change to a amer reinsurance vessel is written to the audit table with the user id and a timestamp.
The amer reinsurance vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 12 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Reinsurance team.
