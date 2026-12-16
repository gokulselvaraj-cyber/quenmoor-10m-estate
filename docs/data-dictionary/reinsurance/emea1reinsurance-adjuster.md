# Emea1Reinsurance Adjuster

Every change to a emea1reinsurance adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1reinsurance adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 10 |
| port of discharge | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| port of loading | str | 5 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
