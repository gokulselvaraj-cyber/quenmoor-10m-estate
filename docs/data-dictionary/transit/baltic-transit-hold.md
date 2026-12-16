# Baltic Transit Hold

Every change to a baltic transit hold is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic transit hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| settlement date | date | 8 |

Owner: Claims team.
