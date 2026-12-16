# Levant2Offshore Carrier

The nightly batch picks up open levant2offshore carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2offshore carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 12 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| cargo class | code | 4 |
| insured name | str | 60 |

Owner: Operations team.
