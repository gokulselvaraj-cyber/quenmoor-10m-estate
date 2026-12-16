# Offshore Currency

The nightly batch picks up open offshore currency records and carries them into the bordereau extract.
Finance reconciles the offshore currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| line count | int | 5 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| created ts | ts | 26 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Reinsurance team.
