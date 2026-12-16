# Emea1Marine Incident

The nightly batch picks up open emea1marine incident records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1marine incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |

Owner: Finance team.
