# Amer1Project Warranty

Every change to a amer1project warranty is written to the audit table with the user id and a timestamp.
The amer1project warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 10 |
| insured name | str | 60 |
| quantity | int | 9 |
| country code | code | 2 |
| line count | int | 5 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Reinsurance team.
