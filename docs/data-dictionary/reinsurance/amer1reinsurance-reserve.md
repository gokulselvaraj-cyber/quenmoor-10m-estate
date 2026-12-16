# Amer1Reinsurance Reserve

Every change to a amer1reinsurance reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1reinsurance reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 10 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Finance team.
