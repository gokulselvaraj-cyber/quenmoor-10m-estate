# Emea Reinsurance Endorsement

The nightly batch picks up open emea reinsurance endorsement records and carries them into the bordereau extract.
Every change to a emea reinsurance endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| line count | int | 5 |
| currency code | code | 3 |
| broker ref | str | 14 |
| status code | code | 3 |
| sum insured | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
