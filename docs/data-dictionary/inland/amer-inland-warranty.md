# Amer Inland Warranty

Finance reconciles the amer inland warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer inland warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| created by | str | 12 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Underwriting team.
