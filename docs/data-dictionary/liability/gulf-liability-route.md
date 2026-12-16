# Gulf Liability Route

The nightly batch picks up open gulf liability route records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf liability route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| line count | int | 5 |
| currency code | code | 3 |
| surveyor ref | str | 12 |

Owner: Claims team.
