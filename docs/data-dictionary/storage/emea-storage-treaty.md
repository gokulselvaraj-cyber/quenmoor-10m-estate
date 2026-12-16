# Emea Storage Treaty

The emea storage treaty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea storage treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 16 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| quantity | int | 9 |
| created by | str | 12 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| net amount | dec | 15 |

Owner: Claims team.
