# Apac Reinsurance Carrier

The apac reinsurance carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac reinsurance carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| status code | code | 3 |
| peril code | code | 4 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| insured name | str | 60 |

Owner: Operations team.
