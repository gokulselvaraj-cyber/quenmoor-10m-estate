# Amer Reinsurance Excess

The nightly batch picks up open amer reinsurance excess records and carries them into the bordereau extract.
Every change to a amer reinsurance excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 10 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.
