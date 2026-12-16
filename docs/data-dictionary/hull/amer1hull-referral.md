# Amer1Hull Referral

The amer1hull referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1hull referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| country code | code | 2 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.
