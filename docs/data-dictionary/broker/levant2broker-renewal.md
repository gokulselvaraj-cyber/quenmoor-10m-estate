# Levant2Broker Renewal

Finance reconciles the levant2broker renewal totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2broker renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| net amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Underwriting team.
