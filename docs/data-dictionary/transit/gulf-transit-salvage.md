# Gulf Transit Salvage

Finance reconciles the gulf transit salvage totals against the ledger at the end of each period.
The nightly batch picks up open gulf transit salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| settlement date | date | 8 |
| effective date | date | 8 |
| country code | code | 2 |

Owner: Underwriting team.
