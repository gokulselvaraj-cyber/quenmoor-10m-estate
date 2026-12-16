# Amer Transit Certificate

Every change to a amer transit certificate is written to the audit table with the user id and a timestamp.
Every change to a amer transit certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Claims team.
