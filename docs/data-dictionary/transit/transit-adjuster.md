# Transit Adjuster

The nightly batch picks up open transit adjuster records and carries them into the bordereau extract.
The nightly batch picks up open transit adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 16 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| expiry date | date | 8 |

Owner: Reinsurance team.
