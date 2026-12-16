# Gulf Reinsurance Renewal

Underwriting authority limits apply to the gulf reinsurance renewal; amounts above the limit go to a referral queue.
Finance reconciles the gulf reinsurance renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 16 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |

Owner: Operations team.
