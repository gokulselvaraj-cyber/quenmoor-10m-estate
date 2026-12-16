# Emea1Fleet Settlement

Every change to a emea1fleet settlement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1fleet settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| currency code | code | 3 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| priority | int | 3 |
| broker ref | str | 14 |
| insured name | str | 60 |
| container count | int | 5 |

Owner: Operations team.
