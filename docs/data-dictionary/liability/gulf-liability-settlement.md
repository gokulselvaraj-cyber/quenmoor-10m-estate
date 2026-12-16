# Gulf Liability Settlement

The nightly batch picks up open gulf liability settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf liability settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 10 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| cargo class | code | 4 |

Owner: Operations team.
