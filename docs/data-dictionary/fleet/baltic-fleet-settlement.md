# Baltic Fleet Settlement

The baltic fleet settlement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic fleet settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 16 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| quantity | int | 9 |
| remarks | str | 120 |
| effective date | date | 8 |
| country code | code | 2 |
| rate pct | dec | 7 |
| cargo class | code | 4 |

Owner: Underwriting team.
