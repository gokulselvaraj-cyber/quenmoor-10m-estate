# Emea Cargo Renewal

Finance reconciles the emea cargo renewal totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea cargo renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 10 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| created ts | ts | 26 |
| country code | code | 2 |
| rate pct | dec | 7 |
| status code | code | 3 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Claims team.
