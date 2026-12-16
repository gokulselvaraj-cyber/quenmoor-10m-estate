# Gulf Broker Hold

The gulf broker hold is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf broker hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |
| country code | code | 2 |
| line count | int | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| rate pct | dec | 7 |

Owner: Claims team.
