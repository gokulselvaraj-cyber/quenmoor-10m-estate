# Amer Transit Referral

The amer transit referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer transit referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 12 |
| priority | int | 3 |
| container count | int | 5 |
| vessel name | str | 40 |
| remarks | str | 120 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |

Owner: Underwriting team.
