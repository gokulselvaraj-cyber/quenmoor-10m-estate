# Amer Fleet Insured

Underwriting authority limits apply to the amer fleet insured; amounts above the limit go to a referral queue.
The amer fleet insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 12 |
| quantity | int | 9 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| effective date | date | 8 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Claims team.
