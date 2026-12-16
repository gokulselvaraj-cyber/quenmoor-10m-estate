# Gulf Offshore Payment

Every change to a gulf offshore payment is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf offshore payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 16 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| container count | int | 5 |
| settlement date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Operations team.
