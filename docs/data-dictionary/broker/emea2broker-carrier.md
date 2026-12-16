# Emea2Broker Carrier

Underwriting authority limits apply to the emea2broker carrier; amounts above the limit go to a referral queue.
Finance reconciles the emea2broker carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 10 |
| priority | int | 3 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Claims team.
