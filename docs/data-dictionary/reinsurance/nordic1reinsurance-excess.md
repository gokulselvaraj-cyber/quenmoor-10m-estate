# Nordic1Reinsurance Excess

The nightly batch picks up open nordic1reinsurance excess records and carries them into the bordereau extract.
The nightly batch picks up open nordic1reinsurance excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 10 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |

Owner: Reinsurance team.
