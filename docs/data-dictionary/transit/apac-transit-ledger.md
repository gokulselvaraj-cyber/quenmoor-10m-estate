# Apac Transit Ledger

The apac transit ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac transit ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| priority | int | 3 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |

Owner: Claims team.
