# Nordic1Offshore Payment

The nightly batch picks up open nordic1offshore payment records and carries them into the bordereau extract.
The nightly batch picks up open nordic1offshore payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 16 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| currency code | code | 3 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Underwriting team.
