# Gulf Reinsurance Limit

The nightly batch picks up open gulf reinsurance limit records and carries them into the bordereau extract.
The gulf reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
