# Apac1Transit Warranty

Underwriting authority limits apply to the apac1transit warranty; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1transit warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| line count | int | 5 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Underwriting team.
