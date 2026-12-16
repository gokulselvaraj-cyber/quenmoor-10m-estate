# Baltic1Offshore Instalment

Finance reconciles the baltic1offshore instalment totals against the ledger at the end of each period.
Every change to a baltic1offshore instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| insured name | str | 60 |

Owner: Underwriting team.
