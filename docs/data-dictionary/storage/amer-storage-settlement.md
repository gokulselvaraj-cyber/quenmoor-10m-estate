# Amer Storage Settlement

Every change to a amer storage settlement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer storage settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| line count | int | 5 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
