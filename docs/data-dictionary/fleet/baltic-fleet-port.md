# Baltic Fleet Port

Underwriting authority limits apply to the baltic fleet port; amounts above the limit go to a referral queue.
The baltic fleet port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| priority | int | 3 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| contact email | str | 80 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
