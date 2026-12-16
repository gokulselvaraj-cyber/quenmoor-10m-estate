# Emea2Inland Vessel

Underwriting authority limits apply to the emea2inland vessel; amounts above the limit go to a referral queue.
Finance reconciles the emea2inland vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Reinsurance team.
