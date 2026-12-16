# Baltic1Transit Reconciliation

Every change to a baltic1transit reconciliation is written to the audit table with the user id and a timestamp.
The baltic1transit reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| country code | code | 2 |
| broker ref | str | 14 |

Owner: Finance team.
