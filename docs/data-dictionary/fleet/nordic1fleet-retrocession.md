# Nordic1Fleet Retrocession

The nightly batch picks up open nordic1fleet retrocession records and carries them into the bordereau extract.
The nordic1fleet retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 12 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| effective date | date | 8 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Claims team.
