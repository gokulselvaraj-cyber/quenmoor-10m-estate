# Amer Reinsurance Container

Every change to a amer reinsurance container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer reinsurance container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 16 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| peril code | code | 4 |
| country code | code | 2 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Finance team.
