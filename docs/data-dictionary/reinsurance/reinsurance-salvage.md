# Reinsurance Salvage

Every change to a reinsurance salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the reinsurance salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| created by | str | 12 |
| country code | code | 2 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| remarks | str | 120 |

Owner: Finance team.
