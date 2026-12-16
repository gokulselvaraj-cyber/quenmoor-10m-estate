# Levant Storage Cession

The nightly batch picks up open levant storage cession records and carries them into the bordereau extract.
The levant storage cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Operations team.
