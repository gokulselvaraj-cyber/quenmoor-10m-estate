# Amer1Offshore Statement

The amer1offshore statement is created when the broker binds cover and is closed once the final settlement is posted.
The amer1offshore statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| cargo class | code | 4 |
| container count | int | 5 |
| vessel name | str | 40 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| settlement date | date | 8 |

Owner: Underwriting team.
