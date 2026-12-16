# Nordic1Hull Insured

The nordic1hull insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1hull insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
