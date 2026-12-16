# Apac Marine Peril

Every change to a apac marine peril is written to the audit table with the user id and a timestamp.
Finance reconciles the apac marine peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| created ts | ts | 26 |
| currency code | code | 3 |
| broker ref | str | 14 |

Owner: Reinsurance team.
