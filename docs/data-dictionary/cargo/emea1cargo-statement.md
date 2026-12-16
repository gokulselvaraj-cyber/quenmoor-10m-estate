# Emea1Cargo Statement

Underwriting authority limits apply to the emea1cargo statement; amounts above the limit go to a referral queue.
The emea1cargo statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 12 |
| priority | int | 3 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| country code | code | 2 |
| status code | code | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
