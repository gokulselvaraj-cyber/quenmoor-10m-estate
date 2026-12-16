# Nordic1Transit Settlement

The nightly batch picks up open nordic1transit settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1transit settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 10 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| created by | str | 12 |
| surveyor ref | str | 12 |

Owner: Operations team.
