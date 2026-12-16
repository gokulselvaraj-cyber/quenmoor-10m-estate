# Iberia1Cargo Adjuster

The nightly batch picks up open iberia1cargo adjuster records and carries them into the bordereau extract.
The nightly batch picks up open iberia1cargo adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Underwriting team.
