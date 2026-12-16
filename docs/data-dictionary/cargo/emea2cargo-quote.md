# Emea2Cargo Quote

Every change to a emea2cargo quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2cargo quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 10 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| port of loading | str | 5 |
| lien flag | bool | 1 |

Owner: Operations team.
