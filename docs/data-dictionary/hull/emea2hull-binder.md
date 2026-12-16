# Emea2Hull Binder

Finance reconciles the emea2hull binder totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2hull binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 10 |
| effective date | date | 8 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Claims team.
