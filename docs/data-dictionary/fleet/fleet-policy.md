# Fleet Policy

Finance reconciles the fleet policy totals against the ledger at the end of each period.
The nightly batch picks up open fleet policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 12 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| country code | code | 2 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
