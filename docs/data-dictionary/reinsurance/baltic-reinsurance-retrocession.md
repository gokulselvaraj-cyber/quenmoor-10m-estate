# Baltic Reinsurance Retrocession

The baltic reinsurance retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic reinsurance retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| created by | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| gross amount | dec | 15 |

Owner: Claims team.
