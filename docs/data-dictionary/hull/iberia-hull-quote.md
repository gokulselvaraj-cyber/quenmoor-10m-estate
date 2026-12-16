# Iberia Hull Quote

Every change to a iberia hull quote is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia hull quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| line count | int | 5 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Claims team.
