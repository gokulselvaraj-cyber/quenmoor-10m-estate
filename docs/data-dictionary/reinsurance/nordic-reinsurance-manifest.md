# Nordic Reinsurance Manifest

Every change to a nordic reinsurance manifest is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic reinsurance manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 16 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| created by | str | 12 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| line count | int | 5 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
