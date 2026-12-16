# Amer1Transit Journal

Finance reconciles the amer1transit journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1transit journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| line count | int | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Claims team.
