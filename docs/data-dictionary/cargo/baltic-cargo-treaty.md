# Baltic Cargo Treaty

The baltic cargo treaty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic cargo treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Reinsurance team.
