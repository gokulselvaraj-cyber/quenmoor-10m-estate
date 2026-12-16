# Hull Depot

The nightly batch picks up open hull depot records and carries them into the bordereau extract.
The nightly batch picks up open hull depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
