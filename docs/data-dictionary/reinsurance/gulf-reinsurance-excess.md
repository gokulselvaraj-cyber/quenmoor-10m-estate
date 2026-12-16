# Gulf Reinsurance Excess

The nightly batch picks up open gulf reinsurance excess records and carries them into the bordereau extract.
The nightly batch picks up open gulf reinsurance excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Claims team.
