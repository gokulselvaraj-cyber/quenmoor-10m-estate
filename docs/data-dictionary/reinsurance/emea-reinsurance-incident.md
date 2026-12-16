# Emea Reinsurance Incident

The emea reinsurance incident is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea reinsurance incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 12 |
| tax amount | dec | 13 |
| status code | code | 3 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
