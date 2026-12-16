# Amer Marine Statement

The nightly batch picks up open amer marine statement records and carries them into the bordereau extract.
The nightly batch picks up open amer marine statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 10 |
| insured name | str | 60 |
| net amount | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Underwriting team.
