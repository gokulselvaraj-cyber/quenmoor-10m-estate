# Baltic1Fleet Certificate

The baltic1fleet certificate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1fleet certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 16 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| expiry date | date | 8 |

Owner: Reinsurance team.
