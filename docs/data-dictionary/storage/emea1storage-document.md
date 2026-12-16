# Emea1Storage Document

Underwriting authority limits apply to the emea1storage document; amounts above the limit go to a referral queue.
Finance reconciles the emea1storage document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| currency code | code | 3 |
| remarks | str | 120 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| country code | code | 2 |
| status code | code | 3 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |

Owner: Operations team.
