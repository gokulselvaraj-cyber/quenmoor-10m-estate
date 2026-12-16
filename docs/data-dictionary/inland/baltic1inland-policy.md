# Baltic1Inland Policy

Every change to a baltic1inland policy is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1inland policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 16 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |

Owner: Underwriting team.
