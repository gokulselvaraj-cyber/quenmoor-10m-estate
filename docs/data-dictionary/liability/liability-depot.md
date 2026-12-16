# Liability Depot

Every change to a liability depot is written to the audit table with the user id and a timestamp.
Finance reconciles the liability depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| port of loading | str | 5 |
| peril code | code | 4 |
| expiry date | date | 8 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Finance team.
