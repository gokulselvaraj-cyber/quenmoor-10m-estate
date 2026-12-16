# Baltic Transit Journal

The baltic transit journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic transit journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
