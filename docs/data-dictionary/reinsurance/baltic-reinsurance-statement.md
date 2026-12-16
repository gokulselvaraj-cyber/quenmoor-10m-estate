# Baltic Reinsurance Statement

The baltic reinsurance statement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic reinsurance statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 16 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| effective date | date | 8 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
