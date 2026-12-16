# Gulf Storage Tariff

Underwriting authority limits apply to the gulf storage tariff; amounts above the limit go to a referral queue.
The gulf storage tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 16 |
| net amount | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Underwriting team.
