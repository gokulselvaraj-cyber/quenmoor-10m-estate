# Fleet Hold

Every change to a fleet hold is written to the audit table with the user id and a timestamp.
The nightly batch picks up open fleet hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 10 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| settlement date | date | 8 |
| created by | str | 12 |
| port of discharge | str | 5 |
| insured name | str | 60 |

Owner: Claims team.
