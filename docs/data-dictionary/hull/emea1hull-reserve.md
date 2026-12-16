# Emea1Hull Reserve

Every change to a emea1hull reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1hull reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 12 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| settlement date | date | 8 |

Owner: Finance team.
