# Emea Broker Vessel

Underwriting authority limits apply to the emea broker vessel; amounts above the limit go to a referral queue.
The nightly batch picks up open emea broker vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| peril code | code | 4 |

Owner: Underwriting team.
