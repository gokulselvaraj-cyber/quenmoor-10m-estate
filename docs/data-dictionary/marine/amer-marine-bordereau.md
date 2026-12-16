# Amer Marine Bordereau

Underwriting authority limits apply to the amer marine bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open amer marine bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 10 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| effective date | date | 8 |
| priority | int | 3 |
| sum insured | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |

Owner: Finance team.
