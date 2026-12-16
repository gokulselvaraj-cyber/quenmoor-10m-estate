# Offshore Reconciliation

The nightly batch picks up open offshore reconciliation records and carries them into the bordereau extract.
Underwriting authority limits apply to the offshore reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| country code | code | 2 |
| quantity | int | 9 |

Owner: Operations team.
