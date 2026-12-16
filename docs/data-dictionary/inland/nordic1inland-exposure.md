# Nordic1Inland Exposure

Finance reconciles the nordic1inland exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1inland exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| container count | int | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
