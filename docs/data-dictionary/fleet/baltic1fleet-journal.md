# Baltic1Fleet Journal

Underwriting authority limits apply to the baltic1fleet journal; amounts above the limit go to a referral queue.
Finance reconciles the baltic1fleet journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 16 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |

Owner: Reinsurance team.
