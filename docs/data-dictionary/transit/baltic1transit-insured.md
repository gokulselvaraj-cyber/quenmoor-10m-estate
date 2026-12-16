# Baltic1Transit Insured

The nightly batch picks up open baltic1transit insured records and carries them into the bordereau extract.
The baltic1transit insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| expiry date | date | 8 |
| line count | int | 5 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Finance team.
