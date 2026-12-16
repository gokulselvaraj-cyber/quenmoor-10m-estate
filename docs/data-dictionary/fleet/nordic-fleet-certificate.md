# Nordic Fleet Certificate

The nightly batch picks up open nordic fleet certificate records and carries them into the bordereau extract.
The nightly batch picks up open nordic fleet certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| quantity | int | 9 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| currency code | code | 3 |
| container count | int | 5 |

Owner: Underwriting team.
