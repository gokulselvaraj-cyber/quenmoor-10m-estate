# Emea Storage Surveyor

The nightly batch picks up open emea storage surveyor records and carries them into the bordereau extract.
Finance reconciles the emea storage surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 10 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| status code | code | 3 |
| effective date | date | 8 |

Owner: Operations team.
