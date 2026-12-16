# Iberia Broker Lineslip

The iberia broker lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia broker lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Claims team.
