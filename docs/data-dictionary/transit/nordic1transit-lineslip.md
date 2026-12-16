# Nordic1Transit Lineslip

Underwriting authority limits apply to the nordic1transit lineslip; amounts above the limit go to a referral queue.
Every change to a nordic1transit lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| container count | int | 5 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Claims team.
