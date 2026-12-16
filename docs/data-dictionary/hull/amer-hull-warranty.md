# Amer Hull Warranty

Finance reconciles the amer hull warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer hull warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| remarks | str | 120 |

Owner: Claims team.
