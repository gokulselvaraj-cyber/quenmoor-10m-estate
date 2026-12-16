# Emea Reinsurance Excess

Every change to a emea reinsurance excess is written to the audit table with the user id and a timestamp.
The emea reinsurance excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 16 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| vessel name | str | 40 |
| priority | int | 3 |
| country code | code | 2 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
