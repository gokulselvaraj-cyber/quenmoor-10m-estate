# Amer Marine Adjuster

The amer marine adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer marine adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 12 |
| port of discharge | str | 5 |
| priority | int | 3 |
| remarks | str | 120 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |

Owner: Operations team.
