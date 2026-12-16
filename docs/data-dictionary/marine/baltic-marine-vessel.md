# Baltic Marine Vessel

Finance reconciles the baltic marine vessel totals against the ledger at the end of each period.
Every change to a baltic marine vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 10 |
| expiry date | date | 8 |
| created by | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| settlement date | date | 8 |

Owner: Underwriting team.
