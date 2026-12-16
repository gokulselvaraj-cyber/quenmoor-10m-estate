# Gulf Liability Claim

The nightly batch picks up open gulf liability claim records and carries them into the bordereau extract.
Every change to a gulf liability claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 12 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Operations team.
