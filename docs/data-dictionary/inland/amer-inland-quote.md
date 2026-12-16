# Amer Inland Quote

Underwriting authority limits apply to the amer inland quote; amounts above the limit go to a referral queue.
The nightly batch picks up open amer inland quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |

Owner: Claims team.
