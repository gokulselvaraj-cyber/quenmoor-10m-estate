# Levant2Transit Retrocession

The levant2transit retrocession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2transit retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |

Owner: Finance team.
