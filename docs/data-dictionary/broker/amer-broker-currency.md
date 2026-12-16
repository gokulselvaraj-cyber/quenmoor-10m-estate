# Amer Broker Currency

Every change to a amer broker currency is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer broker currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| priority | int | 3 |
| remarks | str | 120 |
| quantity | int | 9 |
| settlement date | date | 8 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
