# Iberia Broker Statement

Underwriting authority limits apply to the iberia broker statement; amounts above the limit go to a referral queue.
The iberia broker statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 10 |
| status code | code | 3 |
| line count | int | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |

Owner: Finance team.
