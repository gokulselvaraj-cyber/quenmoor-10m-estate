# Gulf Liability Depot

The nightly batch picks up open gulf liability depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf liability depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 16 |
| cargo class | code | 4 |
| priority | int | 3 |
| status code | code | 3 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| tax amount | dec | 13 |

Owner: Claims team.
