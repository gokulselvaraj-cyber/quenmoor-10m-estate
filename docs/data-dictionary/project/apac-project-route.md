# Apac Project Route

Every change to a apac project route is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac project route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 12 |
| country code | code | 2 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Underwriting team.
