# Hull Manifest

Finance reconciles the hull manifest totals against the ledger at the end of each period.
The nightly batch picks up open hull manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Claims team.
