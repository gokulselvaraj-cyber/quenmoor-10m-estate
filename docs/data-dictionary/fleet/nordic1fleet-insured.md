# Nordic1Fleet Insured

The nightly batch picks up open nordic1fleet insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1fleet insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| line count | int | 5 |
| tax amount | dec | 13 |
| created by | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
