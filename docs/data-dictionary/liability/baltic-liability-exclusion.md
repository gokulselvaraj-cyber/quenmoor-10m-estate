# Baltic Liability Exclusion

The nightly batch picks up open baltic liability exclusion records and carries them into the bordereau extract.
The nightly batch picks up open baltic liability exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| country code | code | 2 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| status code | code | 3 |

Owner: Claims team.
