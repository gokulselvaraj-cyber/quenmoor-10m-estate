# Apac1Broker Lineslip

The apac1broker lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1broker lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| created by | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| treaty ref | str | 12 |

Owner: Claims team.
