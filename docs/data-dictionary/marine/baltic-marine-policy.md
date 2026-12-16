# Baltic Marine Policy

Every change to a baltic marine policy is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic marine policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
