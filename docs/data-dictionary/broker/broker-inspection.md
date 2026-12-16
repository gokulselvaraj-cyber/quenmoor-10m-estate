# Broker Inspection

Every change to a broker inspection is written to the audit table with the user id and a timestamp.
The nightly batch picks up open broker inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| country code | code | 2 |
| container count | int | 5 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |

Owner: Finance team.
