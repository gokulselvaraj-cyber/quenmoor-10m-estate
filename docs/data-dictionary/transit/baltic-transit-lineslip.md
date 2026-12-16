# Baltic Transit Lineslip

The baltic transit lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic transit lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 16 |
| cargo class | code | 4 |
| effective date | date | 8 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Operations team.
