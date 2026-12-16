# Emea1Transit Bordereau

Every change to a emea1transit bordereau is written to the audit table with the user id and a timestamp.
The emea1transit bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| currency code | code | 3 |
| remarks | str | 120 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| status code | code | 3 |

Owner: Reinsurance team.
