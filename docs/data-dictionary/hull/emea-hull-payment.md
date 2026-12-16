# Emea Hull Payment

Finance reconciles the emea hull payment totals against the ledger at the end of each period.
The nightly batch picks up open emea hull payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| created by | str | 12 |
| cargo class | code | 4 |
| container count | int | 5 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| vessel name | str | 40 |

Owner: Operations team.
