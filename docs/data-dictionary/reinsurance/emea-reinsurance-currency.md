# Emea Reinsurance Currency

Finance reconciles the emea reinsurance currency totals against the ledger at the end of each period.
The nightly batch picks up open emea reinsurance currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Reinsurance team.
