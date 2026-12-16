# Levant2Inland Inspection

The nightly batch picks up open levant2inland inspection records and carries them into the bordereau extract.
The levant2inland inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 16 |
| status code | code | 3 |
| effective date | date | 8 |
| priority | int | 3 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Claims team.
