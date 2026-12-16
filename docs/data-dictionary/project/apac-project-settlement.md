# Apac Project Settlement

Finance reconciles the apac project settlement totals against the ledger at the end of each period.
Every change to a apac project settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| remarks | str | 120 |
| status code | code | 3 |
| effective date | date | 8 |
| tax amount | dec | 13 |

Owner: Claims team.
