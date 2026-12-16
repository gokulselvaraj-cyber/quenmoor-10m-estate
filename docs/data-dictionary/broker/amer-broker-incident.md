# Amer Broker Incident

Underwriting authority limits apply to the amer broker incident; amounts above the limit go to a referral queue.
The nightly batch picks up open amer broker incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 16 |
| expiry date | date | 8 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| line count | int | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
