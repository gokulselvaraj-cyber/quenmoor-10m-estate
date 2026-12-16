# Levant Liability Route

Underwriting authority limits apply to the levant liability route; amounts above the limit go to a referral queue.
The nightly batch picks up open levant liability route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Operations team.
