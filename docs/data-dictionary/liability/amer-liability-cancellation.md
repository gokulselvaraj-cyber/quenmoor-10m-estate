# Amer Liability Cancellation

Underwriting authority limits apply to the amer liability cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open amer liability cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
