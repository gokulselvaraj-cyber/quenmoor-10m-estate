# Apac Fleet Binder

Underwriting authority limits apply to the apac fleet binder; amounts above the limit go to a referral queue.
Every change to a apac fleet binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
