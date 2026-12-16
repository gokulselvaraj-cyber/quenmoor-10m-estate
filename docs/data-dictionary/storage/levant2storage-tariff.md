# Levant2Storage Tariff

The nightly batch picks up open levant2storage tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2storage tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 10 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
