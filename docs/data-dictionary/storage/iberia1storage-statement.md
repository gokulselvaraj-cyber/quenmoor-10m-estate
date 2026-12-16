# Iberia1Storage Statement

The nightly batch picks up open iberia1storage statement records and carries them into the bordereau extract.
The nightly batch picks up open iberia1storage statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 10 |
| line count | int | 5 |
| net amount | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Operations team.
