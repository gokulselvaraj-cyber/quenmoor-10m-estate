# Gulf1Liability Lineslip

Underwriting authority limits apply to the gulf1liability lineslip; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1liability lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| currency code | code | 3 |

Owner: Claims team.
