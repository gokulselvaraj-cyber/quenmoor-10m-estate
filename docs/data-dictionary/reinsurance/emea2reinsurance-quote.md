# Emea2Reinsurance Quote

Underwriting authority limits apply to the emea2reinsurance quote; amounts above the limit go to a referral queue.
The emea2reinsurance quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Claims team.
