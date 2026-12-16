# Nordic Fleet Rate

The nightly batch picks up open nordic fleet rate records and carries them into the bordereau extract.
The nightly batch picks up open nordic fleet rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 10 |
| created ts | ts | 26 |
| peril code | code | 4 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| created by | str | 12 |
| container count | int | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
