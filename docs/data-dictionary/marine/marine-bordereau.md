# Marine Bordereau

Underwriting authority limits apply to the marine bordereau; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the marine bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| line count | int | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| created by | str | 12 |

Owner: Operations team.
