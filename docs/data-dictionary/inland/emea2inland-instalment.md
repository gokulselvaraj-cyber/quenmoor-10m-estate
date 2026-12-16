# Emea2Inland Instalment

Underwriting authority limits apply to the emea2inland instalment; amounts above the limit go to a referral queue.
Finance reconciles the emea2inland instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| effective date | date | 8 |
| created ts | ts | 26 |

Owner: Claims team.
