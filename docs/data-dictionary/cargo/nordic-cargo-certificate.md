# Nordic Cargo Certificate

Underwriting authority limits apply to the nordic cargo certificate; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic cargo certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 12 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Operations team.
