# Levant Marine Retrocession

The nightly batch picks up open levant marine retrocession records and carries them into the bordereau extract.
The levant marine retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.
