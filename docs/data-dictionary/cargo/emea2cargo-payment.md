# Emea2Cargo Payment

Every change to a emea2cargo payment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2cargo payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 10 |
| port of discharge | str | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
