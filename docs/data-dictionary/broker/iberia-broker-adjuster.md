# Iberia Broker Adjuster

The iberia broker adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia broker adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| country code | code | 2 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Claims team.
