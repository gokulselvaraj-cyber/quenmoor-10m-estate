# Apac Broker Carrier

The apac broker carrier is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac broker carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 16 |
| created by | str | 12 |
| tax amount | dec | 13 |
| country code | code | 2 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Operations team.
