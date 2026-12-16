# Baltic Fleet Tariff

Underwriting authority limits apply to the baltic fleet tariff; amounts above the limit go to a referral queue.
The baltic fleet tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 10 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| broker ref | str | 14 |

Owner: Underwriting team.
