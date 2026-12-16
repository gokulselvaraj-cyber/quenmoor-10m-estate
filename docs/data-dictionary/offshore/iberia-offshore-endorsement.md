# Iberia Offshore Endorsement

The nightly batch picks up open iberia offshore endorsement records and carries them into the bordereau extract.
Every change to a iberia offshore endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| created by | str | 12 |
| insured name | str | 60 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Claims team.
