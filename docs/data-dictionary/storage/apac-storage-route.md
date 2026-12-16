# Apac Storage Route

Underwriting authority limits apply to the apac storage route; amounts above the limit go to a referral queue.
The nightly batch picks up open apac storage route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| vessel name | str | 40 |
| created by | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| country code | code | 2 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
