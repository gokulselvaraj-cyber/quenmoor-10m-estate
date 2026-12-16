# Gulf1Project Voyage

Every change to a gulf1project voyage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1project voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| line count | int | 5 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
