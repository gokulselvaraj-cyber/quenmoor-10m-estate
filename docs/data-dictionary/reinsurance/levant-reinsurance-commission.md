# Levant Reinsurance Commission

The nightly batch picks up open levant reinsurance commission records and carries them into the bordereau extract.
Every change to a levant reinsurance commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
