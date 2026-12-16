# Gulf Hull Exclusion

The gulf hull exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf hull exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 16 |
| country code | code | 2 |
| line count | int | 5 |
| priority | int | 3 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
