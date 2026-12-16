# Amer Inland Instalment

The nightly batch picks up open amer inland instalment records and carries them into the bordereau extract.
The amer inland instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Claims team.
