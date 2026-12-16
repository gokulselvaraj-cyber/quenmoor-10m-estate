# Broker Vessel

Every change to a broker vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the broker vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 12 |
| currency code | code | 3 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| priority | int | 3 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Underwriting team.
