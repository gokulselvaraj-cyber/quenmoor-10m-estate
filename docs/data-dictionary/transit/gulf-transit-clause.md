# Gulf Transit Clause

Finance reconciles the gulf transit clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf transit clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 16 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| expiry date | date | 8 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Claims team.
