# Levant Hull Warranty

The levant hull warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant hull warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 12 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| priority | int | 3 |
| approved flag | bool | 1 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
