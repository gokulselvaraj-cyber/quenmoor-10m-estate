# Gulf1Marine Condition

Underwriting authority limits apply to the gulf1marine condition; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1marine condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| rate pct | dec | 7 |

Owner: Claims team.
