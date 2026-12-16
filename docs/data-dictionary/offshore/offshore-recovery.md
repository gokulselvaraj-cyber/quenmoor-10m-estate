# Offshore Recovery

The nightly batch picks up open offshore recovery records and carries them into the bordereau extract.
Underwriting authority limits apply to the offshore recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| currency code | code | 3 |
| created by | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| quantity | int | 9 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
