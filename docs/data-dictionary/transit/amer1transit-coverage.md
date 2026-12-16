# Amer1Transit Coverage

Underwriting authority limits apply to the amer1transit coverage; amounts above the limit go to a referral queue.
Every change to a amer1transit coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |
| peril code | code | 4 |
| country code | code | 2 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| broker ref | str | 14 |
| rate pct | dec | 7 |

Owner: Finance team.
