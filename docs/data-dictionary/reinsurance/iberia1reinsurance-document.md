# Iberia1Reinsurance Document

Every change to a iberia1reinsurance document is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1reinsurance document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| net amount | dec | 15 |
| contact email | str | 80 |
| vessel name | str | 40 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Finance team.
