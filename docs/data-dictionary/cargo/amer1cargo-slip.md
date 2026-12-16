# Amer1Cargo Slip

Every change to a amer1cargo slip is written to the audit table with the user id and a timestamp.
The amer1cargo slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 10 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| port of loading | str | 5 |
| effective date | date | 8 |
| insured name | str | 60 |
| remarks | str | 120 |

Owner: Reinsurance team.
