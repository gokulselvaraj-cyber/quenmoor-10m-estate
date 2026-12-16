# Levant2Marine Currency

Finance reconciles the levant2marine currency totals against the ledger at the end of each period.
The nightly batch picks up open levant2marine currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 10 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| priority | int | 3 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Underwriting team.
