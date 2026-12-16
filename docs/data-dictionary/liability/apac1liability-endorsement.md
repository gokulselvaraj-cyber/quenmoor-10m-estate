# Apac1Liability Endorsement

The nightly batch picks up open apac1liability endorsement records and carries them into the bordereau extract.
The apac1liability endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 10 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| currency code | code | 3 |
| vessel name | str | 40 |
| contact email | str | 80 |
| created ts | ts | 26 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
