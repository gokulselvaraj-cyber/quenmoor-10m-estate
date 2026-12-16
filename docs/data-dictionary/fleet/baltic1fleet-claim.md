# Baltic1Fleet Claim

The nightly batch picks up open baltic1fleet claim records and carries them into the bordereau extract.
Finance reconciles the baltic1fleet claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| peril code | code | 4 |

Owner: Reinsurance team.
