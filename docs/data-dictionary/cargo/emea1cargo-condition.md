# Emea1Cargo Condition

The nightly batch picks up open emea1cargo condition records and carries them into the bordereau extract.
Every change to a emea1cargo condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| broker ref | str | 14 |
| priority | int | 3 |
| cargo class | code | 4 |

Owner: Finance team.
