# Gulf1Offshore Exclusion

Finance reconciles the gulf1offshore exclusion totals against the ledger at the end of each period.
Every change to a gulf1offshore exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| country code | code | 2 |
| vessel name | str | 40 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| container count | int | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
