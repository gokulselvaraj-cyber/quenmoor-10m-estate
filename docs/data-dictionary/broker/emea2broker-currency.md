# Emea2Broker Currency

Finance reconciles the emea2broker currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2broker currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| container count | int | 5 |
| country code | code | 2 |

Owner: Reinsurance team.
