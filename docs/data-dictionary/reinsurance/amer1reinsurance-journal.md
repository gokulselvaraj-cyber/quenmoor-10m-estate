# Amer1Reinsurance Journal

Every change to a amer1reinsurance journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1reinsurance journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| container count | int | 5 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| port of discharge | str | 5 |

Owner: Finance team.
