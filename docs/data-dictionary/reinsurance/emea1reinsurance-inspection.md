# Emea1Reinsurance Inspection

Every change to a emea1reinsurance inspection is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1reinsurance inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 16 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| container count | int | 5 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |

Owner: Finance team.
