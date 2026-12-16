# Apac1Marine Incident

The nightly batch picks up open apac1marine incident records and carries them into the bordereau extract.
Every change to a apac1marine incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 16 |
| created by | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |
| cargo class | code | 4 |
| peril code | code | 4 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| currency code | code | 3 |
| vessel name | str | 40 |

Owner: Underwriting team.
