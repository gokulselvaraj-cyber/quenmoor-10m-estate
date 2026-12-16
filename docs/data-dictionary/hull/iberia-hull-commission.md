# Iberia Hull Commission

Every change to a iberia hull commission is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia hull commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 10 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Claims team.
