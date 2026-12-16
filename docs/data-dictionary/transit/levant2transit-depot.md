# Levant2Transit Depot

The nightly batch picks up open levant2transit depot records and carries them into the bordereau extract.
Finance reconciles the levant2transit depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| vessel name | str | 40 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
