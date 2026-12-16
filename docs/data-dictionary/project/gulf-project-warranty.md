# Gulf Project Warranty

Underwriting authority limits apply to the gulf project warranty; amounts above the limit go to a referral queue.
Every change to a gulf project warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 10 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| remarks | str | 120 |
| lien flag | bool | 1 |

Owner: Finance team.
