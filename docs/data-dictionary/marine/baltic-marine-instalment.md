# Baltic Marine Instalment

The nightly batch picks up open baltic marine instalment records and carries them into the bordereau extract.
The baltic marine instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Claims team.
