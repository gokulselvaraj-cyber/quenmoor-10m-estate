# Amer Cargo Statement

Every change to a amer cargo statement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer cargo statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Finance team.
