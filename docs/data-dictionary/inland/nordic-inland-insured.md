# Nordic Inland Insured

The nordic inland insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic inland insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| container count | int | 5 |
| line count | int | 5 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
