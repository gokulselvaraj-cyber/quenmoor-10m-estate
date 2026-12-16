# Gulf1Project Exclusion

The gulf1project exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1project exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 10 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Reinsurance team.
