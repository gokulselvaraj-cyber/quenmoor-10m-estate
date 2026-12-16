# Emea Fleet Binder

Underwriting authority limits apply to the emea fleet binder; amounts above the limit go to a referral queue.
Every change to a emea fleet binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 16 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Claims team.
