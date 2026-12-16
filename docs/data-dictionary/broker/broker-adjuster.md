# Broker Adjuster

Underwriting authority limits apply to the broker adjuster; amounts above the limit go to a referral queue.
The nightly batch picks up open broker adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 12 |
| created ts | ts | 26 |
| status code | code | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
