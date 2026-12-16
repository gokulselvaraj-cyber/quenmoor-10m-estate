# Emea1Fleet Reserve

The nightly batch picks up open emea1fleet reserve records and carries them into the bordereau extract.
The emea1fleet reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| quantity | int | 9 |

Owner: Operations team.
