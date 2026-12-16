# Gulf1Offshore Manifest

Underwriting authority limits apply to the gulf1offshore manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1offshore manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 10 |
| cargo class | code | 4 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Underwriting team.
