# Emea1Reinsurance Vessel

Every change to a emea1reinsurance vessel is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1reinsurance vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 10 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| status code | code | 3 |
| broker ref | str | 14 |

Owner: Finance team.
