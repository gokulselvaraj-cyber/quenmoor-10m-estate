# Liability Reserve

Every change to a liability reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open liability reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Operations team.
