# Emea2Broker Binder

Underwriting authority limits apply to the emea2broker binder; amounts above the limit go to a referral queue.
Every change to a emea2broker binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
