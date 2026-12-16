# Amer Marine Binder

The nightly batch picks up open amer marine binder records and carries them into the bordereau extract.
Every change to a amer marine binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| priority | int | 3 |

Owner: Operations team.
