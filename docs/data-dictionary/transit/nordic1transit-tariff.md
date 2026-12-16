# Nordic1Transit Tariff

The nordic1transit tariff is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1transit tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
