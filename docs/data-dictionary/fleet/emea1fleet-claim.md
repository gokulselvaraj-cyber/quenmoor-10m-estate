# Emea1Fleet Claim

Every change to a emea1fleet claim is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1fleet claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 16 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| contact email | str | 80 |

Owner: Underwriting team.
