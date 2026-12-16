# Amer1Reinsurance Document

Every change to a amer1reinsurance document is written to the audit table with the user id and a timestamp.
The amer1reinsurance document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| settlement date | date | 8 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.
