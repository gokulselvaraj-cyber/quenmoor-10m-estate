# Emea1Offshore Claim

Underwriting authority limits apply to the emea1offshore claim; amounts above the limit go to a referral queue.
Finance reconciles the emea1offshore claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 12 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |

Owner: Claims team.
