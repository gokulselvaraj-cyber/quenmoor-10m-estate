# Levant Storage Exclusion

Underwriting authority limits apply to the levant storage exclusion; amounts above the limit go to a referral queue.
The levant storage exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| settlement date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Reinsurance team.
