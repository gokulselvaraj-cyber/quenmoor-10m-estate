# Nordic Transit Exclusion

The nordic transit exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic transit exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 16 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |

Owner: Reinsurance team.
