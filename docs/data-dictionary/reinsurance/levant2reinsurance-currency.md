# Levant2Reinsurance Currency

Every change to a levant2reinsurance currency is written to the audit table with the user id and a timestamp.
The levant2reinsurance currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |

Owner: Claims team.
