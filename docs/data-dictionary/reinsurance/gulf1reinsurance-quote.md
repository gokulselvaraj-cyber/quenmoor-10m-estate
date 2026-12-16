# Gulf1Reinsurance Quote

Underwriting authority limits apply to the gulf1reinsurance quote; amounts above the limit go to a referral queue.
The gulf1reinsurance quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| line count | int | 5 |
| created ts | ts | 26 |
| quantity | int | 9 |

Owner: Reinsurance team.
