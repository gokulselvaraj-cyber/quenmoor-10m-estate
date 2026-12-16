# Levant2Hull Allocation

Underwriting authority limits apply to the levant2hull allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2hull allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 10 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |
| line count | int | 5 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Finance team.
