# Apac Offshore Binder

The apac offshore binder is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac offshore binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| status code | code | 3 |
| vessel name | str | 40 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
