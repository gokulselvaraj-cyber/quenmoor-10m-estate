# Amer Project Condition

The nightly batch picks up open amer project condition records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer project condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| port of loading | str | 5 |
| remarks | str | 120 |

Owner: Claims team.
