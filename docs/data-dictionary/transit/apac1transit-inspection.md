# Apac1Transit Inspection

Underwriting authority limits apply to the apac1transit inspection; amounts above the limit go to a referral queue.
The apac1transit inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| effective date | date | 8 |
| created ts | ts | 26 |
| country code | code | 2 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
