# Nordic1Transit Deductible

Underwriting authority limits apply to the nordic1transit deductible; amounts above the limit go to a referral queue.
Every change to a nordic1transit deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 12 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
