# Iberia1Storage Exposure

Every change to a iberia1storage exposure is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1storage exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 10 |
| insured name | str | 60 |
| created ts | ts | 26 |
| status code | code | 3 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |

Owner: Reinsurance team.
