# Levant Project Commission

The levant project commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant project commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 16 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| created by | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Finance team.
