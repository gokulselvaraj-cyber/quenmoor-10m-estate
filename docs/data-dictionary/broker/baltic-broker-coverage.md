# Baltic Broker Coverage

Underwriting authority limits apply to the baltic broker coverage; amounts above the limit go to a referral queue.
The baltic broker coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Underwriting team.
