# Levant Transit Vessel

Underwriting authority limits apply to the levant transit vessel; amounts above the limit go to a referral queue.
The nightly batch picks up open levant transit vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| contact email | str | 80 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
