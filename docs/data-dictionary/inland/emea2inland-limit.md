# Emea2Inland Limit

Finance reconciles the emea2inland limit totals against the ledger at the end of each period.
The nightly batch picks up open emea2inland limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 12 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.
