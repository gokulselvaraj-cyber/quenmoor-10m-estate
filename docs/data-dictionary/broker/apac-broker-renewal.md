# Apac Broker Renewal

The nightly batch picks up open apac broker renewal records and carries them into the bordereau extract.
The apac broker renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 12 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| cargo class | code | 4 |

Owner: Underwriting team.
