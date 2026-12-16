# Iberia Project Currency

Every change to a iberia project currency is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia project currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| country code | code | 2 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
