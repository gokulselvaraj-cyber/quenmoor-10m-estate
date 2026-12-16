# Levant Marine Insured

The nightly batch picks up open levant marine insured records and carries them into the bordereau extract.
Every change to a levant marine insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| expiry date | date | 8 |
| container count | int | 5 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Operations team.
