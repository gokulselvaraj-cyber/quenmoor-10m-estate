# Baltic Liability Rate

Underwriting authority limits apply to the baltic liability rate; amounts above the limit go to a referral queue.
Finance reconciles the baltic liability rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 16 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| status code | code | 3 |
| remarks | str | 120 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| quantity | int | 9 |
| line count | int | 5 |

Owner: Underwriting team.
