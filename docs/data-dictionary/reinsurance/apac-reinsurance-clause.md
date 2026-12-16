# Apac Reinsurance Clause

The apac reinsurance clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac reinsurance clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| quantity | int | 9 |
| created by | str | 12 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Operations team.
