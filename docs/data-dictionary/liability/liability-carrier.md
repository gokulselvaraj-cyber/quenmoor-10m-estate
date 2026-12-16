# Liability Carrier

Every change to a liability carrier is written to the audit table with the user id and a timestamp.
The nightly batch picks up open liability carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 16 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| net amount | dec | 15 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Finance team.
