# Gulf Fleet Adjuster

The nightly batch picks up open gulf fleet adjuster records and carries them into the bordereau extract.
The nightly batch picks up open gulf fleet adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| contact email | str | 80 |
| settlement date | date | 8 |

Owner: Underwriting team.
