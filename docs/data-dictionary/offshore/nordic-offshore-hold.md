# Nordic Offshore Hold

The nightly batch picks up open nordic offshore hold records and carries them into the bordereau extract.
The nightly batch picks up open nordic offshore hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 10 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| country code | code | 2 |
| created by | str | 12 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Finance team.
