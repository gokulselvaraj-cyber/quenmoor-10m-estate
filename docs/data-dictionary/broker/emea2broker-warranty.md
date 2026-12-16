# Emea2Broker Warranty

The nightly batch picks up open emea2broker warranty records and carries them into the bordereau extract.
The emea2broker warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| approved flag | bool | 1 |
| priority | int | 3 |
| insured name | str | 60 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
