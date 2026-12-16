# Levant2Transit Vessel

The levant2transit vessel is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2transit vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Claims team.
