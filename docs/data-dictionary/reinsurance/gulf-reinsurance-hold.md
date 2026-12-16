# Gulf Reinsurance Hold

The gulf reinsurance hold is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf reinsurance hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |

Owner: Operations team.
