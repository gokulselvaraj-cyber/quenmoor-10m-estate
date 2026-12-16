# Emea Reinsurance Inspection

The emea reinsurance inspection is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea reinsurance inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| vessel name | str | 40 |
| priority | int | 3 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |

Owner: Claims team.
