# Levant Hull Peril

Underwriting authority limits apply to the levant hull peril; amounts above the limit go to a referral queue.
The levant hull peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| line count | int | 5 |
| status code | code | 3 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| contact email | str | 80 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.
