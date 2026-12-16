# Baltic Reinsurance Surveyor

The nightly batch picks up open baltic reinsurance surveyor records and carries them into the bordereau extract.
The baltic reinsurance surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 10 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
