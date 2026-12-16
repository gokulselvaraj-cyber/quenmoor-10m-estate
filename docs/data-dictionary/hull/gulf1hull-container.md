# Gulf1Hull Container

Underwriting authority limits apply to the gulf1hull container; amounts above the limit go to a referral queue.
Finance reconciles the gulf1hull container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
