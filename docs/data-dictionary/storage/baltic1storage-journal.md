# Baltic1Storage Journal

Finance reconciles the baltic1storage journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1storage journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |
| created by | str | 12 |
| expiry date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Reinsurance team.
