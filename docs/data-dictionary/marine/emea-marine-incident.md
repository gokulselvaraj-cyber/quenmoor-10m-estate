# Emea Marine Incident

Underwriting authority limits apply to the emea marine incident; amounts above the limit go to a referral queue.
The emea marine incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 10 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| created ts | ts | 26 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
