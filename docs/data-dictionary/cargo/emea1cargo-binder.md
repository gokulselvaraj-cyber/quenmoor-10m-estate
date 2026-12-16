# Emea1Cargo Binder

The emea1cargo binder is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1cargo binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 16 |
| effective date | date | 8 |
| created by | str | 12 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Claims team.
