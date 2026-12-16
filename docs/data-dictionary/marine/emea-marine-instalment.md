# Emea Marine Instalment

The nightly batch picks up open emea marine instalment records and carries them into the bordereau extract.
Finance reconciles the emea marine instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| line count | int | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| effective date | date | 8 |
| port of loading | str | 5 |
| vessel name | str | 40 |

Owner: Claims team.
