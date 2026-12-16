# Apac1Project Tariff

Underwriting authority limits apply to the apac1project tariff; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1project tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 10 |
| insured name | str | 60 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
