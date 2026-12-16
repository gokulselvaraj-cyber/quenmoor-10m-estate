# Gulf1Marine Insured

The nightly batch picks up open gulf1marine insured records and carries them into the bordereau extract.
The gulf1marine insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 16 |
| contact email | str | 80 |
| net amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| container count | int | 5 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.
