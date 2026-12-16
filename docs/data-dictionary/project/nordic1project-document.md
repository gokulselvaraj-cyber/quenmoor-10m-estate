# Nordic1Project Document

Underwriting authority limits apply to the nordic1project document; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1project document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 16 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Reinsurance team.
