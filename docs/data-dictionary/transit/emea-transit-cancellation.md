# Emea Transit Cancellation

Underwriting authority limits apply to the emea transit cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open emea transit cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 10 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| peril code | code | 4 |
| country code | code | 2 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
