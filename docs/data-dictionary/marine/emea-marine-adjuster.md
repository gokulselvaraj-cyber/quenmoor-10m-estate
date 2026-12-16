# Emea Marine Adjuster

Underwriting authority limits apply to the emea marine adjuster; amounts above the limit go to a referral queue.
The emea marine adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 12 |
| tax amount | dec | 13 |
| line count | int | 5 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| created by | str | 12 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Operations team.
