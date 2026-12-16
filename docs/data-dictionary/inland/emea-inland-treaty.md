# Emea Inland Treaty

The emea inland treaty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea inland treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 12 |
| status code | code | 3 |
| country code | code | 2 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| net amount | dec | 15 |

Owner: Underwriting team.
