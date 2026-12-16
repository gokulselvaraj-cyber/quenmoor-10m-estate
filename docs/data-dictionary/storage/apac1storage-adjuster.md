# Apac1Storage Adjuster

Every change to a apac1storage adjuster is written to the audit table with the user id and a timestamp.
The apac1storage adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 16 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| line count | int | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| country code | code | 2 |

Owner: Reinsurance team.
