# Amer1Transit Hold

The nightly batch picks up open amer1transit hold records and carries them into the bordereau extract.
The nightly batch picks up open amer1transit hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| peril code | code | 4 |
| priority | int | 3 |
| country code | code | 2 |
| created by | str | 12 |
| created ts | ts | 26 |

Owner: Finance team.
