# Baltic1Storage Invoice

The baltic1storage invoice is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1storage invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 16 |
| country code | code | 2 |
| line count | int | 5 |
| peril code | code | 4 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
