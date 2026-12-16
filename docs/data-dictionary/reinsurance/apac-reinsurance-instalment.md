# Apac Reinsurance Instalment

Every change to a apac reinsurance instalment is written to the audit table with the user id and a timestamp.
The apac reinsurance instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 16 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| country code | code | 2 |
| peril code | code | 4 |

Owner: Reinsurance team.
