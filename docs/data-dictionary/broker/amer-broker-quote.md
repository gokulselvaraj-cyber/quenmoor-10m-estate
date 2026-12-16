# Amer Broker Quote

Underwriting authority limits apply to the amer broker quote; amounts above the limit go to a referral queue.
Every change to a amer broker quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| remarks | str | 120 |
| effective date | date | 8 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Reinsurance team.
