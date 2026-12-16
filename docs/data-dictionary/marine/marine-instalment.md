# Marine Instalment

The nightly batch picks up open marine instalment records and carries them into the bordereau extract.
The nightly batch picks up open marine instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
