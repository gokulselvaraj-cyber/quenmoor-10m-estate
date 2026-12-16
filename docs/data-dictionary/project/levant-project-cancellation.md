# Levant Project Cancellation

Underwriting authority limits apply to the levant project cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open levant project cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 12 |
| vessel name | str | 40 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| container count | int | 5 |
| effective date | date | 8 |
| settlement date | date | 8 |
| sum insured | dec | 15 |

Owner: Finance team.
