# Amer1Marine Salvage

Underwriting authority limits apply to the amer1marine salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1marine salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 12 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
