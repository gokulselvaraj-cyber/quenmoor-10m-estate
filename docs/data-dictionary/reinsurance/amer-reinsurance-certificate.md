# Amer Reinsurance Certificate

Underwriting authority limits apply to the amer reinsurance certificate; amounts above the limit go to a referral queue.
Every change to a amer reinsurance certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 16 |
| lien flag | bool | 1 |
| country code | code | 2 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Finance team.
