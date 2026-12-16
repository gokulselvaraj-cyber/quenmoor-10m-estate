# Nordic1Transit Allocation

The nightly batch picks up open nordic1transit allocation records and carries them into the bordereau extract.
Every change to a nordic1transit allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |

Owner: Underwriting team.
