# Iberia Inland Exposure

Every change to a iberia inland exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia inland exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| broker ref | str | 14 |
| approved flag | bool | 1 |

Owner: Claims team.
