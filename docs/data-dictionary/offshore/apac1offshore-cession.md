# Apac1Offshore Cession

The nightly batch picks up open apac1offshore cession records and carries them into the bordereau extract.
Every change to a apac1offshore cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| currency code | code | 3 |
| effective date | date | 8 |

Owner: Claims team.
