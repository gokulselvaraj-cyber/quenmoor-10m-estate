# Baltic Offshore Deductible

The baltic offshore deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic offshore deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| line count | int | 5 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| quantity | int | 9 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
