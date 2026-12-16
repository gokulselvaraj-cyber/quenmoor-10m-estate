# Emea1Liability Accumulation

Underwriting authority limits apply to the emea1liability accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1liability accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 10 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
