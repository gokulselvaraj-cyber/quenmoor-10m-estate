# Amer1Project Depot

Every change to a amer1project depot is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1project depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 10 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Operations team.
