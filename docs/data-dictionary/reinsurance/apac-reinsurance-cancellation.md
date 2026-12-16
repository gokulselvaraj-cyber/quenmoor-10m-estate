# Apac Reinsurance Cancellation

The nightly batch picks up open apac reinsurance cancellation records and carries them into the bordereau extract.
Every change to a apac reinsurance cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 10 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| contact email | str | 80 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| line count | int | 5 |
| quantity | int | 9 |

Owner: Finance team.
