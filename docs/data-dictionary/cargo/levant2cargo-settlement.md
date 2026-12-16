# Levant2Cargo Settlement

Every change to a levant2cargo settlement is written to the audit table with the user id and a timestamp.
The levant2cargo settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| effective date | date | 8 |
| remarks | str | 120 |
| status code | code | 3 |
| container count | int | 5 |
| contact email | str | 80 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Claims team.
