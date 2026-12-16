# Emea Hull Referral

Underwriting authority limits apply to the emea hull referral; amounts above the limit go to a referral queue.
Finance reconciles the emea hull referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 10 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| remarks | str | 120 |
| container count | int | 5 |
| country code | code | 2 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |

Owner: Reinsurance team.
