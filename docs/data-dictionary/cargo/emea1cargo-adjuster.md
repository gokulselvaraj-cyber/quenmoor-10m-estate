# Emea1Cargo Adjuster

Finance reconciles the emea1cargo adjuster totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1cargo adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| approved flag | bool | 1 |

Owner: Claims team.
