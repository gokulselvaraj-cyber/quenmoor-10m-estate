# Gulf Transit Tariff

The gulf transit tariff is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf transit tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 16 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Operations team.
