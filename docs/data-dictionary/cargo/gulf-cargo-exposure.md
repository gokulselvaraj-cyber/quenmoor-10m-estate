# Gulf Cargo Exposure

Underwriting authority limits apply to the gulf cargo exposure; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf cargo exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 16 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| status code | code | 3 |
| rate pct | dec | 7 |
| country code | code | 2 |

Owner: Underwriting team.
