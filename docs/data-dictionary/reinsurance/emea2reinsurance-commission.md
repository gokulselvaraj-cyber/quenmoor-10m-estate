# Emea2Reinsurance Commission

The nightly batch picks up open emea2reinsurance commission records and carries them into the bordereau extract.
Finance reconciles the emea2reinsurance commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| net amount | dec | 15 |

Owner: Claims team.
