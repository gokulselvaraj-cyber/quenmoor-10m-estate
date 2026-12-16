# Levant Cargo Audit

The levant cargo audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant cargo audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Operations team.
