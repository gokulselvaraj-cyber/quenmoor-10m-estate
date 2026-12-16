# Amer1Fleet Exclusion

The nightly batch picks up open amer1fleet exclusion records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1fleet exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| broker ref | str | 14 |
| priority | int | 3 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Operations team.
