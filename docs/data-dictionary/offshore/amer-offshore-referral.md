# Amer Offshore Referral

The amer offshore referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer offshore referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 12 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
