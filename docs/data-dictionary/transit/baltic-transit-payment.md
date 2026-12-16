# Baltic Transit Payment

The nightly batch picks up open baltic transit payment records and carries them into the bordereau extract.
The baltic transit payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 10 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| contact email | str | 80 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| container count | int | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
