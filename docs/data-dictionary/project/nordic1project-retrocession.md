# Nordic1Project Retrocession

The nordic1project retrocession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1project retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
