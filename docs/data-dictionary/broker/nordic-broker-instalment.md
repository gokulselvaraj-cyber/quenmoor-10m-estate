# Nordic Broker Instalment

Finance reconciles the nordic broker instalment totals against the ledger at the end of each period.
Every change to a nordic broker instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 16 |
| container count | int | 5 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Underwriting team.
