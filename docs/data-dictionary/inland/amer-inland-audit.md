# Amer Inland Audit

Every change to a amer inland audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer inland audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Reinsurance team.
