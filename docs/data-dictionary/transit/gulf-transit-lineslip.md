# Gulf Transit Lineslip

The gulf transit lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf transit lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 16 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |
| peril code | code | 4 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |

Owner: Reinsurance team.
