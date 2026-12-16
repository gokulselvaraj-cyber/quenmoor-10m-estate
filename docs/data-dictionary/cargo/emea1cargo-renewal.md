# Emea1Cargo Renewal

Finance reconciles the emea1cargo renewal totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1cargo renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 16 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| priority | int | 3 |
| contact email | str | 80 |
| effective date | date | 8 |
| status code | code | 3 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
