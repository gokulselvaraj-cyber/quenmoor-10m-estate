# Baltic Transit Allocation

The nightly batch picks up open baltic transit allocation records and carries them into the bordereau extract.
Every change to a baltic transit allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 16 |
| expiry date | date | 8 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
