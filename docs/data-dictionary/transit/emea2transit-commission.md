# Emea2Transit Commission

The emea2transit commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2transit commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 16 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| line count | int | 5 |
| treaty ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Underwriting team.
