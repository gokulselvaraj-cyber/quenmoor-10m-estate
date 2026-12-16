# Gulf Fleet Statement

The nightly batch picks up open gulf fleet statement records and carries them into the bordereau extract.
The nightly batch picks up open gulf fleet statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.
