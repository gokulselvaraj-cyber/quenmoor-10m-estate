# Emea2Storage Depot

Finance reconciles the emea2storage depot totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2storage depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 10 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| country code | code | 2 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |

Owner: Reinsurance team.
