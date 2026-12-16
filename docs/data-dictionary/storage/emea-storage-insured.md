# Emea Storage Insured

The nightly batch picks up open emea storage insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea storage insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
