# Baltic Transit Audit

The nightly batch picks up open baltic transit audit records and carries them into the bordereau extract.
The nightly batch picks up open baltic transit audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| priority | int | 3 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
