# Amer Storage Journal

The amer storage journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer storage journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| created by | str | 12 |
| priority | int | 3 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
