# Apac Broker Endorsement

The nightly batch picks up open apac broker endorsement records and carries them into the bordereau extract.
The nightly batch picks up open apac broker endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 16 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| remarks | str | 120 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Finance team.
