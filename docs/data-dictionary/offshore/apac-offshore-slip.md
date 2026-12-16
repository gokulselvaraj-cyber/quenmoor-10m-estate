# Apac Offshore Slip

Underwriting authority limits apply to the apac offshore slip; amounts above the limit go to a referral queue.
Finance reconciles the apac offshore slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 10 |
| rate pct | dec | 7 |
| line count | int | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| contact email | str | 80 |
| cargo class | code | 4 |
| created by | str | 12 |
| vessel name | str | 40 |

Owner: Underwriting team.
