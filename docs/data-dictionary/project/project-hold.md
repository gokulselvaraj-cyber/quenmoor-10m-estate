# Project Hold

The nightly batch picks up open project hold records and carries them into the bordereau extract.
Underwriting authority limits apply to the project hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| priority | int | 3 |
| line count | int | 5 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Finance team.
