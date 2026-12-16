# Emea Inland Incident

The nightly batch picks up open emea inland incident records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea inland incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| container count | int | 5 |
| status code | code | 3 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| vessel name | str | 40 |
| currency code | code | 3 |

Owner: Underwriting team.
