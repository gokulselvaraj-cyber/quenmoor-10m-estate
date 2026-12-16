# Emea2Liability Recovery

Underwriting authority limits apply to the emea2liability recovery; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2liability recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 10 |
| tax amount | dec | 13 |
| status code | code | 3 |
| insured name | str | 60 |
| currency code | code | 3 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| container count | int | 5 |

Owner: Operations team.
