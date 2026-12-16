# Gulf1Inland Coverage

Every change to a gulf1inland coverage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1inland coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| insured name | str | 60 |

Owner: Claims team.
