# Amer Broker Exposure

Underwriting authority limits apply to the amer broker exposure; amounts above the limit go to a referral queue.
The amer broker exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| insured name | str | 60 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| created by | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Claims team.
