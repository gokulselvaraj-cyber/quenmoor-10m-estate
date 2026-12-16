# Amer1Fleet Tariff

The nightly batch picks up open amer1fleet tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1fleet tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 12 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| quantity | int | 9 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |

Owner: Operations team.
