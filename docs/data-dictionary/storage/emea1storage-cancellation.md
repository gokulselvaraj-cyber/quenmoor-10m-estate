# Emea1Storage Cancellation

Finance reconciles the emea1storage cancellation totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1storage cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 16 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
