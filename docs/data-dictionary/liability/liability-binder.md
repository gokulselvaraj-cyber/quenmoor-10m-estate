# Liability Binder

Underwriting authority limits apply to the liability binder; amounts above the limit go to a referral queue.
The nightly batch picks up open liability binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 12 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Operations team.
