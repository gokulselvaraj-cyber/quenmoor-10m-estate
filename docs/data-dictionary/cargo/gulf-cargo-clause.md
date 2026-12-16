# Gulf Cargo Clause

Finance reconciles the gulf cargo clause totals against the ledger at the end of each period.
The nightly batch picks up open gulf cargo clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 12 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
