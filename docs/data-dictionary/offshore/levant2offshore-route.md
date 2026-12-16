# Levant2Offshore Route

Underwriting authority limits apply to the levant2offshore route; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2offshore route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 12 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
