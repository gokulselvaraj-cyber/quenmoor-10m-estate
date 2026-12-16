# Emea2Liability Tariff

The nightly batch picks up open emea2liability tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2liability tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 16 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Finance team.
