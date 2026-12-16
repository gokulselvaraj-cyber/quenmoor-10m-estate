# Iberia Storage Tariff

The nightly batch picks up open iberia storage tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia storage tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Operations team.
