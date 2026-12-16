# Emea2Transit Coverage

Underwriting authority limits apply to the emea2transit coverage; amounts above the limit go to a referral queue.
Finance reconciles the emea2transit coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| created by | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Finance team.
