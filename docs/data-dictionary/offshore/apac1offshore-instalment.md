# Apac1Offshore Instalment

Every change to a apac1offshore instalment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1offshore instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| port of loading | str | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |

Owner: Finance team.
