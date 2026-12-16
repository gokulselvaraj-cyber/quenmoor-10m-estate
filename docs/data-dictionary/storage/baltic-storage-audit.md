# Baltic Storage Audit

Every change to a baltic storage audit is written to the audit table with the user id and a timestamp.
Every change to a baltic storage audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 16 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| quantity | int | 9 |

Owner: Reinsurance team.
