# Amer1Inland Tariff

The nightly batch picks up open amer1inland tariff records and carries them into the bordereau extract.
Finance reconciles the amer1inland tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| line count | int | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
