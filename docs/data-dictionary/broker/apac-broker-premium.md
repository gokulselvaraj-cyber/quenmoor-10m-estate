# Apac Broker Premium

Underwriting authority limits apply to the apac broker premium; amounts above the limit go to a referral queue.
The nightly batch picks up open apac broker premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| created by | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |

Owner: Underwriting team.
