# Apac Storage Invoice

Underwriting authority limits apply to the apac storage invoice; amounts above the limit go to a referral queue.
The apac storage invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| status code | code | 3 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| created by | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Underwriting team.
