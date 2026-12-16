# Gulf1Hull Allocation

Every change to a gulf1hull allocation is written to the audit table with the user id and a timestamp.
The gulf1hull allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 10 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| line count | int | 5 |

Owner: Underwriting team.
