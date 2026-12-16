# Nordic Inland Settlement

Every change to a nordic inland settlement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic inland settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 10 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| peril code | code | 4 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| priority | int | 3 |

Owner: Finance team.
