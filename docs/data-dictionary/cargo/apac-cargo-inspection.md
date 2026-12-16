# Apac Cargo Inspection

The apac cargo inspection is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac cargo inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Underwriting team.
