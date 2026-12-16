# Apac Transit Carrier

Underwriting authority limits apply to the apac transit carrier; amounts above the limit go to a referral queue.
The apac transit carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 16 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
