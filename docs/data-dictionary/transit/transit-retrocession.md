# Transit Retrocession

The nightly batch picks up open transit retrocession records and carries them into the bordereau extract.
The transit retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 16 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
