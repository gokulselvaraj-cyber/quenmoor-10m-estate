# Nordic Hull Route

The nightly batch picks up open nordic hull route records and carries them into the bordereau extract.
Every change to a nordic hull route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| net amount | dec | 15 |
| container count | int | 5 |

Owner: Reinsurance team.
