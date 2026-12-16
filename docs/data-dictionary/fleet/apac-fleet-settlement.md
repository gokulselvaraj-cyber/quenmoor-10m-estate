# Apac Fleet Settlement

The nightly batch picks up open apac fleet settlement records and carries them into the bordereau extract.
Every change to a apac fleet settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 16 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Underwriting team.
