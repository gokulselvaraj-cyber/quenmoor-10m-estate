# Baltic Cargo Premium

Underwriting authority limits apply to the baltic cargo premium; amounts above the limit go to a referral queue.
The baltic cargo premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 10 |
| net amount | dec | 15 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| priority | int | 3 |
| port of loading | str | 5 |

Owner: Finance team.
