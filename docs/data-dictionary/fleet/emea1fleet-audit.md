# Emea1Fleet Audit

The nightly batch picks up open emea1fleet audit records and carries them into the bordereau extract.
Every change to a emea1fleet audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Reinsurance team.
