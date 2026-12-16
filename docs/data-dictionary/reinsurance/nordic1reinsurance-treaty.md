# Nordic1Reinsurance Treaty

The nordic1reinsurance treaty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1reinsurance treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 12 |
| contact email | str | 80 |
| effective date | date | 8 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| currency code | code | 3 |

Owner: Claims team.
