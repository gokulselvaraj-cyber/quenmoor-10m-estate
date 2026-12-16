# Gulf1Transit Retrocession

The nightly batch picks up open gulf1transit retrocession records and carries them into the bordereau extract.
The gulf1transit retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |

Owner: Underwriting team.
