# Baltic1Fleet Tariff

The baltic1fleet tariff is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1fleet tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 10 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| created by | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Underwriting team.
