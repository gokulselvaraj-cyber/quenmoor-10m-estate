# Emea2Offshore Hold

Underwriting authority limits apply to the emea2offshore hold; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2offshore hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| cargo class | code | 4 |
| country code | code | 2 |
| created by | str | 12 |
| container count | int | 5 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Underwriting team.
