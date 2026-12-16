# Amer Fleet Exposure

Every change to a amer fleet exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the amer fleet exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
