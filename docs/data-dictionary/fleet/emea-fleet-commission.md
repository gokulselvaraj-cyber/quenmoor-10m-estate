# Emea Fleet Commission

Underwriting authority limits apply to the emea fleet commission; amounts above the limit go to a referral queue.
Finance reconciles the emea fleet commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 16 |
| gross amount | dec | 15 |
| priority | int | 3 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| line count | int | 5 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Finance team.
