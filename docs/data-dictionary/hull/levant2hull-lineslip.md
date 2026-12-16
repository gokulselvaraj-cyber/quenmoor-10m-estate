# Levant2Hull Lineslip

Underwriting authority limits apply to the levant2hull lineslip; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2hull lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
