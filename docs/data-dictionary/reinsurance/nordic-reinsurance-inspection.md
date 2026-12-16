# Nordic Reinsurance Inspection

Underwriting authority limits apply to the nordic reinsurance inspection; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic reinsurance inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |

Owner: Underwriting team.
