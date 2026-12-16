# Liability Document

The liability document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open liability document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 10 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| contact email | str | 80 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
