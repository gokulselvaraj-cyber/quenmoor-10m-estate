# Emea1Broker Statement

Every change to a emea1broker statement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1broker statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| port of loading | str | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| remarks | str | 120 |

Owner: Reinsurance team.
