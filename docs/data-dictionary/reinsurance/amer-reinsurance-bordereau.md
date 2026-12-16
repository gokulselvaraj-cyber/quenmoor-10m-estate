# Amer Reinsurance Bordereau

The nightly batch picks up open amer reinsurance bordereau records and carries them into the bordereau extract.
Every change to a amer reinsurance bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| country code | code | 2 |
| priority | int | 3 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| expiry date | date | 8 |
| effective date | date | 8 |

Owner: Operations team.
