# Apac1Inland Port

The apac1inland port is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1inland port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| priority | int | 3 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
