# Iberia1Project Quote

Every change to a iberia1project quote is written to the audit table with the user id and a timestamp.
The iberia1project quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| broker ref | str | 14 |
| line count | int | 5 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Underwriting team.
