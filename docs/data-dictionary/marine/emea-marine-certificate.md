# Emea Marine Certificate

Finance reconciles the emea marine certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea marine certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 16 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| line count | int | 5 |
| status code | code | 3 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Reinsurance team.
