# Emea Hull Treaty

Underwriting authority limits apply to the emea hull treaty; amounts above the limit go to a referral queue.
The nightly batch picks up open emea hull treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 16 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| contact email | str | 80 |
| priority | int | 3 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |

Owner: Operations team.
