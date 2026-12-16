# Amer1Reinsurance Instalment

The nightly batch picks up open amer1reinsurance instalment records and carries them into the bordereau extract.
Every change to a amer1reinsurance instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| peril code | code | 4 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
