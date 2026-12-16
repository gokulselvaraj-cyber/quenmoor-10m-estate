# Gulf Broker Tariff

Underwriting authority limits apply to the gulf broker tariff; amounts above the limit go to a referral queue.
The gulf broker tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 16 |
| settlement date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| port of discharge | str | 5 |
| container count | int | 5 |
| created by | str | 12 |
| quantity | int | 9 |
| vessel name | str | 40 |

Owner: Reinsurance team.
